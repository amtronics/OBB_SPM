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
#include "configure.h"
#include "dot_util.h"
#include "settings_mpu9250.h"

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

  if (!dot->getStandbyFlag() && !dot->getPreserveSession()) {
    lora_initialise();
  }
  display_config();

  flash_config = &ConfigFile::getInstance();
  configure_check();

  Imu accel(flash_config->get_accel_lp_threshold(),
            flash_config->get_accel_lp_frequency(),
            flash_config->get_accel_low_pass_filter(),
            flash_config->get_accel_sample_rate(), ACCEL_FSR);

  accel.begin();

  TiltSensor inclin(flash_config->get_tilt_measurement_period());
  inclin.turn_on();
  inclin.begin();
  inclin.turn_off();

  int join_success, period_check_success = false;
  int process_payload_f = false;
  int active_period_id;
  uint32_t sleep_duration;

  ConfigFile::active_period_f period_flag;

#ifndef __DEBUG__
  dot->setLogLevel(mts::MTSLog::NONE_LEVEL);
#endif

  while (true) {
    payload.reset();

    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_success = !join_network();
    }

    period_check_success = !flash_config->active_period_check(
        &active_period_id, &sleep_duration, &period_flag);

/*  refer to Main.h diagram for details*/
#ifndef __DEBUG__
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
    payload.addAccelerometer(ACCEL_MEAN_CH, 1.1, 2.2, 3.3);
    send_data(payload.getBuffer(), payload.getSize());
    sleep_wake_rtc_or_interrupt(10);
#endif
  }
  return 0;
}
