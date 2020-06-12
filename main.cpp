/*
 * Created Date: Monday, May 11th 2020, 11:16:18 am
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Tue May 19 2020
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

#include "main.h"
#include "RadioEvent.h"
#include "adis16210.h"
#include "configure.h"
#include "dot_util.h"
#include "mpu9250.h"
#include "settings_mpu9250.h"
#include "temp_volt.h"

#define __DEBUG__

mDot *dot = NULL;
Serial pc(USBTX, USBRX, 115200);
CayenneLPP payload(MAX_MSG_SIZE);
ConfigFile *flash_config = NULL;

// main() runs in its own thread in the OS
int main() {
  RadioEvent
      events; // Custom event handler for automatically displaying RX data
  lora::ChannelPlan_EU868 plan;
  dot = mDot::getInstance(&plan);
  MBED_ASSERT(dot);
  dot->setEvents(&events); // attach the custom events handler

  // make sure library logging is turned on
  dot->setLogLevel(mts::MTSLog::DEBUG_LEVEL);

  if (!dot->getStandbyFlag() && !dot->getPreserveSession()) {
    // dot->resetConfig(); // start from a well-known state
    // dot->resetNetworkSession();
    lora_initialise();
  }

  display_config();
  flash_config = ConfigFile::getInstance();
  configure_check();

  Imu accel(flash_config->get_accel_lp_threshold(),
            flash_config->get_accel_lp_frequency(),
            flash_config->get_accel_low_pass_filter(),
            flash_config->get_accel_sample_rate(), ACCEL_FSR);

  accel.setup();

  TiltSensor inclin(flash_config->get_tilt_measurement_period());
  inclin.turn_on();
  inclin.setup();
  inclin.setup_alarms(flash_config->get_accel_lp_threshold());
  inclin.turn_off();

  TempVolt meta_sensor;

  int join_success, period_check_success = false;
  int process_payload_f = false;
  int active_period_id;
  uint32_t sleep_duration;

  ConfigFile::active_period_f period_flag;

#ifndef __DEBUG__
  dot->setLogLevel(mts::MTSLog::NONE_LEVEL);
#endif

  unsigned char count;
  while (true) {
    payload.reset();

#ifndef __DEBUG__
    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_success = !join_network();
    }
#endif

    period_check_success = !flash_config->active_period_check(
        &active_period_id, &sleep_duration, &period_flag);

    logDebug("id:%d, dur:%d, flag:%d", active_period_id, sleep_duration,
             period_flag);

#ifndef __DEBUG__
    /*  refer to Main.h diagram for details*/
    if (!period_check_success) {
      // condition #1
      sleep_wake_rtc(3600); // cant figure out the time - sleep for 1hour and
                            // hope it's fixed

      accel.sleep(1);
      inclin.turn_off();

    } else if (!join_success) {
      if ((period_flag == ConfigFile::_period_end) || active_period_id < 0) {
        // Condition #2
        accel.sleep(1);
        sleep_wake_rtc(sleep_duration);
      } else {
        // Condition #3
        accel.lp_motion_interrupt(1);
        sleep_wake_rtc_or_interrupt(sleep_duration);
      }
      inclin.turn_off();
    } else {
      if (period_flag == ConfigFile::_period_start) {
        // Condition #4
        inclin.turn_on();
        // inclin.sample();
        inclin.turn_off();
        // SEND THE PAYLOAD

        accel.sleep(0);
        accel.lp_motion_interrupt(1);
        sleep_wake_rtc_or_interrupt(sleep_duration);

      } else if (period_flag == ConfigFile::_period_mid) {
        // Condition #5
        accel.sleep(0);
        // accel.sample();
        accel.lp_motion_interrupt(1);
        sleep_wake_rtc_or_interrupt(sleep_duration);
      } else if (period_flag == ConfigFile::_period_end) {
        // Condition #6
        // SEND THE PAYLOAD
        accel.sleep(1);
        sleep_wake_rtc(sleep_duration);
      }
    }

#endif

#ifdef __DEBUG__
    while (true) {
      logDebug("testing inclin.");
      inclin.turn_on();
      inclin.start_measurement();
      inclin.turn_off();
      payload.addTilt(ROLL_CH, inclin.roll);
      payload.addTilt(PITCH_CH, inclin.pitch);

      logDebug("testing accel.");
      accel.start_measurement();
      // payload.addAccelerometer(ACCEL_MEAN_CH, accel.ax_mean, accel.ay_mean,
      //                         accel.az_mean);
      // payload.addAccelerometer(ACCEL_SD_CH, accel.ax_sd, accel.ay_sd,
      //                         accel.az_sd);

      meta_sensor.update();
      payload.addTemperature(TEMPERATURE_CH, meta_sensor.temperature);
      payload.addVoltage(BATT_VOLT_CH, meta_sensor.batt_voltage);

      send_data(payload.getBuffer(), payload.getSize());
      sleep_wake_rtc_or_interrupt(10);
    }

#endif
  }
  return 0;
}
