/*
 * Created Date: Thursday, May 14th 2020, 2:50:43 pm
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
#ifndef MPU9250_H
#define MPU9250_H

#include "inv_mpu.h"
#include "mDot.h"
#include "mbed.h"

class Imu {
private:
  InvMpu mpu9250;
  unsigned short _accel_sens;
  const int FIFO_BUFFER_SIZE = 512; // Max FIFO buffer size
  unsigned short _LP_threshold;
  unsigned short _LP_frequency;
  unsigned short _LPF;
  unsigned short _sample_rate;
  unsigned short _FSR;

public:
  short ax, ay, az;

  Imu(uint16_t threshold, uint16_t lp_frequency, uint16_t low_pass_filter,
      uint16_t sample_frequency, uint16_t accel_fullscale);

  void begin();
  int set_accel_fsr(unsigned char fsr);
  int set_accel_lpf(unsigned short lpf);
  int set_sample_rate(unsigned short rate);
  int is_data_ready(void);
  int update_accel(void);
  int update_fifo(unsigned char *count);
  int reset_fifo(void);
  short is_wake_on_motion(void);
  float calcAccel(int axis);
  int run_calibration();
  int lp_motion_interrupt(unsigned char enable);
  int sleep(unsigned char enable);

  // API
  
};

#endif // MPU9250_H
