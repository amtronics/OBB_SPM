/*
 * Created Date: Wednesday, May 20th 2020, 1:12:57 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified:
 * Modified By:
 * -----
 * Copyright (c) 2020 Omnicom Balfour Beatty
 *
 * Balfour Beatty 2020 - All rights reserved
 * -----
 * HISTORY:
 * Date      	By	Comments
 * ----------	---
 * ----------------------------------------------------------
 */

#include "config_file.h"
#include "main.h"
#include "settings_mpu9250.h"

const int HOUR_IN_MIN = 60; // in minutes
const int MIN_IN_SEC = 60;  // in seconds

ConfigFile::ConfigFile() {

  strcpy(filename, "system.conf");
  FIRST_LAST_WORD = 0x55;
  _active_period_index = 0;

  if (update_cache())
    return;

  // fill in default values since we couldnt update cache from file
  config_cache._first_word = this->FIRST_LAST_WORD;
  config_cache._last_word = this->FIRST_LAST_WORD;

  for (int i = 0; i < 4; i++) {
    config_cache.active_periods[i].start_time = i * 6 * HOUR_IN_MIN;
    config_cache.active_periods[i].end_time = (i * 6 + 1) * HOUR_IN_MIN;
  }

  config_cache.accel_lp_threshold = LP_ACCEL_THR;
  config_cache.accel_lp_frequency = LP_ACCEL_FRQ;
  config_cache.accel_low_pass_filter = ACCEL_LPF;
  config_cache.accel_sample_rate = ACCEL_SAMPLE_RATE;
  config_cache.tilt_measurement_period = MEASUREMENT_PERIOD;
}

ConfigFile *ConfigFile::getInstance() {
  static ConfigFile instance; // Guaranteed to be destroyed.
                              // Instantiated on first use.
  return &instance;
}

/* Returns true if the config file exists on the flash */
int ConfigFile::config_on_flash() {
  std::vector<mDot::mdot_file> files = dot->listUserFiles();

  while (!files.empty()) {
    if (strncmp(files.back().name, this->filename, strlen(this->filename)) == 0)
      return true;
    else
      files.pop_back();
  }

  return false;
}

int ConfigFile::update_cache() {
  int ret;

  if (!config_on_flash())
    return -1;

  if (!dot->readUserFile(this->filename, config_cache._byteArray,
                         sizeof(config_cache._byteArray)))
    return -1;

  if (config_cache._first_word != config_cache._last_word) {
    dot->deleteUserFile(this->filename);
    return -1;
  }

  logInfo("read application settings from flash successfully");
  return 0;
}

int ConfigFile::delete_all_user_files() {
  std::vector<mDot::mdot_file> files = dot->listUserFiles();
  bool ret = true;

  while (!files.empty()) {
    ret &= dot->deleteUserFile(files.back().name);
    files.pop_back();
  }

  return ret;
}

int ConfigFile::update_flash() {
  config_cache._first_word = this->FIRST_LAST_WORD;
  config_cache._last_word = this->FIRST_LAST_WORD;
  int ret;

  if (config_on_flash()) {
    if (!dot->deleteUserFile(this->filename))
      return -1;
  }

  ret = dot->saveUserFile(this->filename, config_cache._byteArray,
                          sizeof(config_cache._byteArray));

  if (!ret)
    return -1;
  else
    return 0;
}

int ConfigFile::set_active_period(uint16_t start, uint16_t end) {

  // wrap around
  if (_active_period_index >= 4)
    _active_period_index = 0;

  // end should be within acceptable 6hr period
  if (end >= (_active_period_index + 1) * 6 * HOUR_IN_MIN ||
      end < _active_period_index * 6 * HOUR_IN_MIN)
    return -1;

  // start should be within acceptable 6hr period
  if (start >= (_active_period_index + 1) * 6 * HOUR_IN_MIN ||
      start < _active_period_index * 6 * HOUR_IN_MIN)
    return -2;

  // should be more than 0 minutes
  if (end < start)
    return -3;

  // max two hours
  if (end > start + 2 * HOUR_IN_MIN)
    return -4;

  config_cache.active_periods[_active_period_index] = {.start_time = start,
                                                       .end_time = end};

  _active_period_index++;
  return 0;
}

int ConfigFile::get_active_period(uint8_t id, uint16_t *start, uint16_t *end) {
  // valid id numbers are 0,1,2,3
  if (id > 3)
    return -1;

  *start = config_cache.active_periods[id].start_time;
  *start = config_cache.active_periods[id].end_time;

  return 0;
}

/**
 *  @brief      gets information about current period
 *  @param[out] active_period_id    0-3: active/  -1:inactive period
 *  @param[out] sleep_duration      sleep duration in seconds
 *  @param[out] period_flag         activce perido flag
 *  @return     0 if successful.
 */
int ConfigFile::active_period_check(int *active_period_id,
                                    uint32_t *sleep_duration,
                                    active_period_f *period_flag) {

  time_t epoch_seconds = time(NULL);

  if (epoch_seconds == (time_t)-1)
    return -1;

  tm *now_time = localtime(&epoch_seconds);
  uint16_t now_minutes = now_time->tm_hour * HOUR_IN_MIN + now_time->tm_min;

  /*
   * 0hr      6hr       12hr       18hr        24hr
   *   P1  /P1   P2  /P2    P3  /P3    P4  /P4
   *S0   S1   S2   S3    S4   S5    S6   S7   S8
   *
   * S: Segement Number
   * P: Period Number
   */

  // The only segment we're not testing is Segment 8
  // int segment_number = 8;

  /*  Sleep till next period start_time -> wake from RTC, Tilt meas.
      Sleep till this period end_time   -> wake from interrupt,  accel meas.
      Sleep till this period end_time   -> wake from RTC, send accel meas.
   */
  for (int i = 0; i < 4; i++) {
    if (now_minutes < config_cache.active_periods[i].start_time) {
      // printf("segment_number = %d", 2 * i);
      *sleep_duration =
          config_cache.active_periods[i].start_time - now_minutes + 1;
      *active_period_id = -1; // inactive period

      break;
    } else if (now_minutes >= config_cache.active_periods[i].start_time &&
               now_minutes <= config_cache.active_periods[i].end_time) {
      // printf("segment_number = %d", 2 * i + 1);

      // 2min check for start/end of an active period
      if (now_minutes <= config_cache.active_periods[i].start_time + 2) {
        *period_flag = _period_start;
      } else if (now_minutes >= config_cache.active_periods[i].end_time - 2) {
        *period_flag = _period_end;
      } else {
        *period_flag = _period_mid;
      }
    }

    if (*period_flag == _period_end)
      *sleep_duration =
          config_cache.active_periods[i + 1].start_time - now_minutes + 1;
    else
      *sleep_duration =
          config_cache.active_periods[i].end_time - now_minutes - 1;

    *active_period_id = i; // ACTIVE PERIOD
    break;
  }

  // segment 8
  if (now_minutes > config_cache.active_periods[3].end_time) {
    *sleep_duration =
        config_cache.active_periods[0].start_time - now_minutes + 1;
    *active_period_id = -1; // inactive period
  }

  if (*active_period_id == -1)
    *period_flag = _inactive;

  *sleep_duration *= MIN_IN_SEC;
  return 0;
}

int ConfigFile::set_accel_lp_threshold(uint16_t param) {
  if (param < 4 || param > 1020)
    return -1;

  config_cache.accel_lp_threshold = param;
  return 0;
}

uint16_t ConfigFile::get_accel_lp_threshold() {
  return config_cache.accel_lp_threshold;
}

int ConfigFile::set_accel_lp_frequency(uint16_t param) {
  if (param < 1 || param > 640)
    return -1;
  config_cache.accel_lp_frequency = param;
  return 0;
}

uint16_t ConfigFile::get_accel_lp_frequency() {
  return config_cache.accel_lp_frequency;
}

int ConfigFile::set_accel_low_pass_filter(uint16_t param) {
  if (param < 5 || param > 188)
    return -1;
  config_cache.accel_low_pass_filter = param;
  return 0;
}

uint16_t ConfigFile::get_accel_low_pass_filter() {
  return config_cache.accel_low_pass_filter;
}

int ConfigFile::set_accel_sample_rate(uint16_t param) {
  if (param < 4 || param > 1000)
    return -1;
  config_cache.accel_sample_rate = param;
  return 0;
}

uint16_t ConfigFile::get_accel_sample_rate() {
  return config_cache.accel_sample_rate;
}

int ConfigFile::set_accel_full_scale_range(uint16_t param) {
  if (param < 2 || param > 16)
    return -1;
  config_cache.accel_full_scale_range = param;
  return 0;
}

uint16_t ConfigFile::get_accel_full_scale_range() {
  return config_cache.accel_full_scale_range;
}

int ConfigFile::set_tilt_measurement_period(uint16_t param) {
  if (param < 1 || param > 10)
    return -1;
  config_cache.tilt_measurement_period = param;
  return 0;
}

uint16_t ConfigFile::get_tilt_measurement_period() {
  return config_cache.tilt_measurement_period;
}
