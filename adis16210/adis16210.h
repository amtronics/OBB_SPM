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

class TiltSensor {
private:
  SPI spi;
  DigitalInOut vdd1, vdd2;
  DigitalIn data_ready; // acitive low
  uint16_t _pitch, _roll;
  uint16_t _sample_duration;
  const uint16_t INC_ID = 0x3F52;
  const float INC_SCALE = 18 / 32.768;
  const float ADIS_VDD_SCALE = 5 / 32.768;

  uint16_t write(bool _rw, uint8_t reg_addr, uint8_t data = 0x00);
  uint16_t read_register(uint8_t reg_addr);

  int test_connection();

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
  float pitch, roll;
  TiltSensor(uint16_t sample_duration);
  void turn_on();
  void turn_off();
  void begin();
  void update_tilt();
};

#endif // ADIS16210_H
