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

  // update cache from flash, return if successfull
  if (update_cache() == 0)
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

  if (config_on_flash()) {
    if (!dot->deleteUserFile(this->filename))
      return -1;
  }

  if (!dot->saveUserFile(this->filename, config_cache._byteArray,
                         sizeof(config_cache._byteArray)))

    return -1;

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

active_period_t ConfigFile::get_active_period(uint8_t id) {
  active_period_t ret;

  // valid id numbers are 0,1,2,3
  if (id > 3)
    id = id % 4;

  ret.start_time = config_cache.active_periods[id].start_time;
  ret.end_time = config_cache.active_periods[id].end_time;

  return ret;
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
