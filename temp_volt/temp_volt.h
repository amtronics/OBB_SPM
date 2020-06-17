/*
 * Created Date: Friday, June 12th 2020, 2:58:35 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Fri Jun 12 2020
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

#include "DS1820.h"
#include "OneWire.h"
#include "mDot.h"
#include "mbed.h"
#include "statistics.h"

class TempVolt {

private:
  DigitalInOut ground_pin;
  AnalogIn batt_voltage_pin, xternal_pwr_pin;
  OneWire one_wire;
  DS1820 *temp_sensor;

  WelfordOnlineStats volt_stat;
  const float batt_voltage_scale = 6;
  const float xtern_voltage_scale = 21.628; // 7.21 * 3

  bool temp_rdy_flag = false;

  void temp_ready_isr();
  void turn_on();
  void turn_off();

public:
  float temperature;
  float batt_voltage;

  TempVolt(PinName groundPin = PA_1, PinName tempDataPin = PC_1,
           PinName voltPin = PB_0, PinName ExternalPower = PB_1);

  void update();
  bool external_power_available();
};
