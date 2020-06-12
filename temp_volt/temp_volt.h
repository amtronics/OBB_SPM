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
#include "mDot.h"
#include "mbed.h"
#include "statistics.h"

class TempVolt {

private:
  DigitalInOut ground_pin;
  AnalogIn voltage_pin;
  PinName temp_data_pin;

  WelfordOnlineStats volt_stat;
  const float voltage_scale = 6 / 32768;
  bool temp_rdy_flag = false;

  void temp_ready_isr() { temp_rdy_flag = true; }

public:
  float temperature;
  float batt_voltage;

  TempVolt(PinName groundPin = PA_1, PinName tempDataPin = PC_1,
           PinName voltPin = PB_0)
      : ground_pin(groundPin, PIN_INPUT, PullNone, 0), voltage_pin(voltPin) {

    temp_data_pin = tempDataPin;
  }

  void update() {
    temp_rdy_flag = false;

    // Set the ground pin
    ground_pin.output();
    ground_pin = 0;

    // Initialise sensor
    DS1820 temp_sensor(temp_data_pin);
    temp_sensor.setResolution(9);

    // Initialise timeout
    LowPowerTimeout t;

    // Start temperature conversion, DO NOT WAIT.
    float timeout = temp_sensor.convertTemperature(false, DS1820::this_device);
    timeout *= 1000; // convert returned wait time from mS to uS

    // wait for timeout ISR to be called before reading temperature
    t.attach_us(callback(this, &TempVolt::temp_ready_isr), timeout);

    logDebug("temp wait time=%f", timeout);
    // read battery voltage
    for (int i = 0; i < 10; i++) {
      volt_stat.update(voltage_pin.read_u16());
      wait_us(10);
    }

    // get mean and scale
    int16_t raw_mean;
    volt_stat.finalise(&raw_mean, NULL, NULL);
    this->batt_voltage = raw_mean * voltage_scale;

    while (!temp_rdy_flag)
      ThisThread::sleep_for(10);

    this->temperature = temp_sensor.temperature();

    if (temperature == DS1820::invalid_conversion)
      logError("Invalid temperature conversion");

    ground_pin.input();
    logDebug("temp=%f,  volt=%f", temperature, batt_voltage);
  }
};
