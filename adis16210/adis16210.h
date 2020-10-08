/*
 * Created Date: Monday, June 1st 2020, 5:18:59 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Tue Jun 02 2020
 * Modified By: Amin Gholamzadeh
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
#ifndef ADIS16210_H
#define ADIS16210_H

#include "mDot.h"
#include "mbed.h"
#include "statistics.h"

class TiltSensor {
private:
  SPI spi;
  DigitalInOut vdd1, vdd2; // These both need to be same direction and value
                           // since they are shorted on PCB
  InterruptIn data_ready;  // acitive low
  WelfordOnlineStats pitch_stat, roll_stat;
  uint16_t _sample_duration;
  const uint16_t INC_ID = 0x3F52;
  const float INC_SCALE = 180.0 / 32768.0;
  const float ADIS_VDD_SCALE = 5.0 / 32768.0;
  volatile bool data_rdy_flag;
  volatile int sample_count;

  uint16_t write(bool _rw, uint8_t reg_addr, uint8_t data = 0x00);
  uint16_t read_register(uint8_t reg_addr);
  void write_word(uint8_t reg_addr, uint16_t data);

  int test_connection();
  void update_tilt_isr();
  bool is_alarm_triggered();

  enum glob_cmd_f {
    _user_ref_alignment = 0x01,
    _pwr_down = 0x02,
    _self_test = 0x04,
    _factory_reset = 0x08,
    _clear_diag_stat = 0x10,
    _flash_test = 0x20,
    _save_to_flash = 0x40,
    _soft_reset = 0x80,
  };

  union diag_stat_t {
    unsigned full : 16;

    struct {
      unsigned int low_byte : 8;
      unsigned int high_byte : 8;
    };

    struct {
      unsigned int vdd_too_low : 1;
      unsigned int vdd_too_high : 1;
      unsigned int flash_failure : 1;
      unsigned int spi_failure : 1;
      unsigned int : 1;
      unsigned int self_test : 1;
      unsigned int flash_test : 1;
      unsigned int data_ready : 1;

      unsigned int alarm_x : 1;
      unsigned int alarm_y : 1;
      unsigned int alarm_z : 1;
      unsigned int alarm_s : 1;
      unsigned int : 4;
    };
  };

  /* adis16210 inclinometer command register structure */
  union adis_command_t {
    /* SPI command to write*/
    unsigned full : 16;

    struct {
      /* command data - zero for read*/
      unsigned cmd_data : 8;
      /* register address*/
      unsigned reg_addr : 7;
      /* write enable; zero for read*/
      unsigned _rw : 1;
    };
  };

public:
  float pitch, roll, vdd;
  TiltSensor(uint16_t sample_duration);
  void turn_on();
  void turn_off();
  void setup();
  void setup_alarms(uint16_t alarm_threshold);
  int start_measurement();
  void update_vdd();
};

#endif // ADIS16210_H
