/*
 * Created Date: Friday, June 12th 2020, 2:58:20 pm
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

#include "temp_volt.h"

void TempVolt::temp_ready_isr() { temp_rdy_flag = true; }

void TempVolt::turn_on() {
  ground_pin.output();
  ground_pin = 0;
}

void TempVolt::turn_off() { ground_pin.input(); }

TempVolt::TempVolt(PinName groundPin, PinName tempDataPin, PinName voltPin,
                   PinName ExternalPower)
    : ground_pin(groundPin, PIN_INPUT, PullNone, 0), batt_voltage_pin(voltPin),
      one_wire(tempDataPin), xternal_pwr_pin(ExternalPower) {
  turn_on();

  temp_sensor = new DS1820(&one_wire);
  if (!temp_sensor->begin()) {
    delete temp_sensor;
    logError("Temp sensor is not found");
  } else {
    logInfo("connected to Temp sensor");
  }

  turn_off();
}

void TempVolt::update() {
  turn_on();
  LowPowerTimeout t;
  temp_rdy_flag = false;

  temp_sensor->setResolution(9);
  temp_sensor->startConversion();

  // ThisThread::sleep_for(95);
  t.attach_us(callback(this, &TempVolt::temp_ready_isr), 950000);

  // read battery voltage
  for (int i = 0; i < 10; i++) {
    volt_stat.update(batt_voltage_pin.read());
    wait_us(50);
  }

  // get battery voltage mean and scaled
  int16_t raw_mean;
  volt_stat.finalise(&raw_mean, NULL, NULL);
  this->batt_voltage = raw_mean * batt_voltage_scale;

  while (!temp_rdy_flag)
    ThisThread::sleep_for(10);

  this->temperature = temp_sensor->read();
  logDebug("temp = %3.1f%cC, volt = %f", this->temperature, 176,
           this->batt_voltage); // read temperature

  turn_off();
}

bool TempVolt::external_power_available() {
  float external_voltage = xternal_pwr_pin.read() * xtern_voltage_scale;
  logDebug("external volt=%f", external_voltage);

  return (external_voltage > 12);
}
