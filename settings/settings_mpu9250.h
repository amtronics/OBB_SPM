/*
 * Created Date: Tuesday, May 19th 2020, 12:09:58 pm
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
#ifndef SETTINGS_MPU9250_H
#define SETTINGS_MPU9250_H

#include "mDot.h"
#include "mbed.h"

struct active_period_t {
  unsigned long start_time;
  unsigned long end_time;
};

const unsigned short LP_ACCEL_THR = 500;      // 500mG = 0.5G
const unsigned short LP_ACCEL_FRQ = 10;       // 10 Hz
const unsigned short ACCEL_LPF = 42;          // LowPassFilter = 42Hz
const unsigned short ACCEL_SAMPLE_RATE = 60;  // 60Hz sampling
const unsigned short ACCEL_FSR = 16;          // 16G Full Scale Range
const unsigned short MEASUREMENT_PERIOD = 10; // 10 seconds

#endif // SETTINGS_MPU9250_H
