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
#include "statistics.h"

class Imu {
private:
  InvMpu mpu9250;
  const int FIFO_BUFFER_SIZE = 512; // Max FIFO buffer size
  const int MAX_SAMPLE_DUR = 10;
  float BUFF_FILL_TIME;
  unsigned short _LP_threshold;
  unsigned short _LP_frequency;
  unsigned short _LPF;
  unsigned short _sample_rate;
  unsigned short _FSR;
  WelfordOnlineStats x_stat, y_stat, z_stat;
  int16_t ax_raw, ay_raw, az_raw;
  int read_fifo();

public:
  float ax_mean, ay_mean, az_mean;
  float ax_sd, ay_sd, az_sd;
  uint16_t activation_counts;

  Imu(uint16_t threshold, uint16_t lp_frequency, uint16_t low_pass_filter,
      uint16_t sample_frequency, uint16_t accel_fullscale);

  void setup();
  int set_accel_fsr(unsigned char fsr);
  int set_accel_lpf(unsigned short lpf);
  int set_sample_rate(unsigned short rate);
  int is_data_ready(void);
  int update_accel(void);
  int reset_fifo(void);
  bool is_wake_on_motion(void);
  int run_calibration();
  int lp_motion_interrupt(unsigned char enable);
  int sleep();
  int wake();
  void start_measurement(void);
  unsigned short fifo_available(void);

  // API
};

#endif // MPU9250_H
