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

  logInfo("Imu called with thr=%d, lp_frq=%d, lpf=%d, frq=%d, fs=%d", threshold,
          lp_frequency, low_pass_filter, sample_frequency, accel_fullscale);

  _LP_threshold = threshold;
  _LP_frequency = lp_frequency;
  _LPF = low_pass_filter;
  _sample_rate = sample_frequency;
  _FSR = accel_fullscale;

  BUFF_FILL_TIME = FIFO_BUFFER_SIZE / (3 * 2 * sample_frequency);
}

void Imu::setup() {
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
  if (enable) {
    sensors = 0; // driver will put the imu to sleep if no sensor is detected
  }

  return mpu9250.mpu_set_sensors(sensors);
}

int Imu::set_accel_fsr(unsigned char fsr) {
  int ret;
  ret = mpu9250.mpu_set_accel_fsr(fsr);
  if (ret)
    return -1;

  return 0;
}

int Imu::set_accel_lpf(unsigned short lpf) { return mpu9250.mpu_set_lpf(lpf); }

int Imu::set_sample_rate(unsigned short rate) {
  return mpu9250.mpu_set_sample_rate(rate);
}

void Imu::start_measurement(void) {
  int sample_count, stationery_sample_count = 0;
  unsigned char remaining = 1;
  int16_t dx, dy, dz;
  // this->x_stat.reset();
  // this->y_stat.reset();
  // this->z_stat.reset();
  this->reset_fifo();

  while (true) {
    while (remaining) {
      update_fifo(&remaining);
      dx = this->x_stat.update(this->ax_raw);
      dy = this->y_stat.update(this->ay_raw);
      dz = this->z_stat.update(this->az_raw);
      sample_count++;

      if (dx < this->_LP_threshold && dy < this->_LP_threshold &&
          dz < this->_LP_threshold) {
        stationery_sample_count++;
      } else {
        stationery_sample_count = 0;
      }
    }
    if (stationery_sample_count > (this->_sample_rate / 2))
      break;
    ThisThread::sleep_for(1000); // wait for buffer to fill
  }

  x_stat.finalise(&ax_raw, NULL, NULL);
  y_stat.finalise(&ay_raw, NULL, NULL);
  z_stat.finalise(&az_raw, NULL, NULL);
  logDebug("RAW: ax=%i, ay=%i, az=%i", ax_raw, ay_raw, az_raw);

  unsigned short sensitivity;
  mpu9250.mpu_get_accel_sens(&sensitivity);
  ax = (float)ax_raw / sensitivity;
  ay = (float)ay_raw / sensitivity;
  az = (float)az_raw / sensitivity;

  logDebug("sample count=%i, ax=%f, ay=%f, az=%f", sample_count, ax, ay, az);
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

  ax_raw = data[0];
  ay_raw = data[1];
  az_raw = data[2];
  return 0;
}

int Imu::update_fifo(unsigned char *count) {
  short accel[3];
  unsigned char sensors;

  if (mpu9250.mpu_read_fifo(NULL, accel, NULL, &sensors, count)) {
    count = 0;
    return -1;
  }

  if (sensors & INV_XYZ_ACCEL) {
    ax_raw = accel[0];
    ay_raw = accel[1];
    az_raw = accel[2];
  }

  return 0;
}

int Imu::reset_fifo(void) { return mpu9250.mpu_reset_fifo(); }

short Imu::is_wake_on_motion(void) {
  short status;
  mpu9250.mpu_get_int_status(&status);
  return (MPU_INT_STATUS_MOT & status);
}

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