/*
 * Created Date: Wednesday, May 20th 2020, 1:13:06 pm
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
#ifndef CONFIG_FILE_H
#define CONFIG_FILE_H

#include "mbed.h"

struct active_period_t {
  uint16_t start_time;
  uint16_t end_time;
};

class ConfigFile {
private:
  typedef union {
    uint8_t _byteArray[32];

    struct {
      uint16_t _first_word; // used for reading

      active_period_t active_periods[4];

      uint16_t accel_lp_threshold;
      uint16_t accel_lp_frequency;
      uint16_t accel_low_pass_filter;
      uint16_t accel_sample_rate;
      uint16_t accel_full_scale_range;

      uint16_t tilt_measurement_period;

      uint16_t _last_word; // used for reading
    };
  } flash_config_t;

  char filename[32];
  int16_t FIRST_LAST_WORD;
  flash_config_t config_cache;
  uint8_t _active_period_index;
  int config_exist();
  ConfigFile();

public:
  static ConfigFile &getInstance() {
    static ConfigFile instance; // Guaranteed to be destroyed.
                                // Instantiated on first use.
    ConfigFile();
    return instance;
  }
  // We can use the better technique of deleting the methods
  // we don't want.
  // Note: Scott Meyers mentions in his Effective Modern
  //       C++ book, that deleted functions should generally
  //       be public as it results in better error messages
  //       due to the compilers behavior to check accessibility
  //       before deleted status
  ConfigFile(ConfigFile const &) = delete;
  void operator=(ConfigFile const &) = delete;

  enum active_period_f {
    _inactive = -1,
    _period_mid = 0,
    _period_start = 1,
    _period_end = 2
  };

  // This functions act on the flash file
  int update_cache();
  int update_flash();
  int delete_all_user_files();

  // This functions act only on the cached copy
  int set_active_period(uint16_t start, uint16_t end);
  int get_active_period(uint8_t id, uint16_t *start, uint16_t *end);
  int active_period_check(int *active_period_id, uint32_t *sleep_duration,
                          active_period_f *period_flag);

  int set_accel_lp_threshold(uint16_t param);
  uint16_t get_accel_lp_threshold();

  int set_accel_lp_frequency(uint16_t param);
  uint16_t get_accel_lp_frequency();

  int set_accel_low_pass_filter(uint16_t param);
  uint16_t get_accel_low_pass_filter();

  int set_accel_sample_rate(uint16_t param);
  uint16_t get_accel_sample_rate();

  int set_accel_full_scale_range(uint16_t param);
  uint16_t get_accel_full_scale_range();

  int set_tilt_measurement_period(uint16_t param);
  uint16_t get_tilt_measurement_period();
};

#endif // CONFIG_FILE_H
