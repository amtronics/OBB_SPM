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

#include "mpu9250.h"
#include "inv_mpu.h"
#include "mpu9250_constants.h"

Imu::Imu(uint16_t threshold, uint16_t lp_frequency, uint16_t low_pass_filter,
         uint16_t sample_frequency, uint16_t accel_fullscale) {

  _LP_threshold = threshold;
  _LP_frequency = lp_frequency;
  _LPF = low_pass_filter;
  _sample_rate = sample_frequency;
  _FSR = accel_fullscale;
}

void Imu::begin() {
  int ret = 0;

  ret = mpu9250.testConnection();
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_init();
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_set_sensors(INV_XYZ_ACCEL);
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_configure_fifo(INV_XYZ_ACCEL);
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_set_sample_rate(_sample_rate);
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_set_accel_fsr(_FSR);
  MBED_ASSERT(!ret);

  ret = mpu9250.mpu_set_lpf(_LPF);
  MBED_ASSERT(!ret);
}

int Imu::sleep(unsigned char enable) {
  unsigned char sensors = INV_XYZ_ACCEL;
  if (!enable) {
    sensors = 0; // driver will put the imu to sleep if no sensor is detected
  }

  return mpu9250.mpu_set_sensors(sensors);
}

int Imu::set_accel_fsr(unsigned char fsr) {
  unsigned short temp;
  int ret;
  ret = mpu9250.mpu_set_accel_fsr(fsr);
  if (ret)
    return -1;

  _accel_sens = mpu9250.mpu_get_accel_sens(&temp);
  return 0;
}

int Imu::set_accel_lpf(unsigned short lpf) { return mpu9250.mpu_set_lpf(lpf); }

int Imu::set_sample_rate(unsigned short rate) {
  return mpu9250.mpu_set_sample_rate(rate);
}

int Imu::is_data_ready(void) {
  short status;
  mpu9250.mpu_get_int_status(&status);
  return (MPU_INT_STATUS_DATA_READY & status);
}

int Imu::update_accel(void) {
  short data[3];
  if (mpu9250.mpu_get_accel_reg(data, NULL))
    return -1;

  ax = data[0];
  ay = data[1];
  az = data[2];
  return 0;
}

int Imu::update_fifo(unsigned char *count) {
  short accel[3];
  unsigned char sensors;

  if (mpu9250.mpu_read_fifo(NULL, accel, NULL, &sensors, count))
    return -1;

  if (sensors & INV_XYZ_ACCEL) {
    ax = accel[0];
    ay = accel[1];
    az = accel[2];
  }

  return 0;
}

int Imu::reset_fifo(void) { return mpu9250.mpu_reset_fifo(); }

short Imu::is_wake_on_motion(void) {
  short status;
  mpu9250.mpu_get_int_status(&status);
  return (MPU_INT_STATUS_MOT & status);
}

float Imu::calcAccel(int axis) { return (float)axis / (float)_accel_sens; }

int Imu::lp_motion_interrupt(unsigned char enable) {
  unsigned short freq = this->_LP_frequency;

  if (!enable) {
    // this will disable the LP mode
    freq = 0;
  }

  return mpu9250.mpu_lp_motion_interrupt(this->_LP_threshold, 0, freq);
}

int Imu::run_calibration() {
  short accel[3], accel_bias[3];
  int ret;
  unsigned char sensors, fifo_count = 0;
  long accel_sum[3] = {0};
  short sample_count = 0;

  if (mpu9250.mpu_reset_fifo())
    return -1;

  ThisThread::sleep_for(1000); // wait for 1s ~ 512B / (2B x 3Axis x 60Hz)

  while (fifo_count) {
    ret = mpu9250.mpu_read_fifo(NULL, accel, NULL, &sensors, &fifo_count);
    if (!ret && sensors == INV_XYZ_ACCEL) {
      accel_sum[0] += accel[0];
      accel_sum[1] += accel[1];
      accel_sum[2] += accel[2];
      sample_count++;
    }
  }

  for (int i = 0; i < 3; i++)
    accel_bias[i] = accel_sum[i] / sample_count;

  // 1G Due to gravity
  if (accel_bias[0] > accel_bias[1] && accel_bias[0] > accel_bias[2])
    accel_bias[0] = -16384 + accel_bias[0];
  else if (accel_bias[1] > accel_bias[0] && accel_bias[1] > accel_bias[2])
    accel_bias[1] = -16384 + accel_bias[1];
  else if (accel_bias[2] > accel_bias[0] && accel_bias[2] > accel_bias[1])
    accel_bias[2] = -16384 + accel_bias[2];

  return 0;
}