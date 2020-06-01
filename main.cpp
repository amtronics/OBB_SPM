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

  // const std::vector<uint8_t> id{0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0xC9,
  // 0xA9};
  // dot->setDeviceId(id);
  // printf("device ID/EUI ------------ %s",
  //       mts::Text::bin2hexString(dot->getDeviceId()).c_str());

  if (!dot->getStandbyFlag()) {
    lora_initialise();
    display_config();
  }

  flash_config = &ConfigFile::getInstance();
  configure_check();

  Imu accel(flash_config->get_accel_lp_threshold(),
            flash_config->get_accel_lp_frequency(),
            flash_config->get_accel_low_pass_filter(),
            flash_config->get_accel_sample_rate(), ACCEL_FSR);

  accel.begin();

  int join_success, period_check_success = false;
  int process_payload_f = false;
  int active_period_id;
  uint32_t sleep_duration;

  ConfigFile::active_period_f period_flag;

  while (true) {

#ifndef __DEBUG__
    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_success = !join_network();
    }
#endif

    period_check_success = !flash_config->active_period_check(
        &active_period_id, &sleep_duration, &period_flag);

#ifndef __DEBUG__
    // condition #1
    if (!period_check_success) {
      // cant figure out the time - sleep for 1hour and hope it's fixed
      sleep_wake_rtc(3600);
      continue;
    }

    // Condition #2
    if ((!join_success && period_flag == ConfigFile::_period_end) ||
        active_period_id < 0) {
      // couldnt join or not in active period
      // sleep till middle of this period
      sleep_wake_rtc(sleep_duration);
      continue;
    }

    // Condition #3
    if (!join_success && active_period_id >= 0 &&
        period_flag != ConfigFile::_period_end) {
          accel.
    }

  
#endif

    if (accel.is_wake_on_motion()) {
      // wake on motion interrupt
      // capture
    } else {
      // woke up from RTC
    }

#ifdef __DEBUG__
    while (true) {
      accel.update_accel();
      float ax = accel.calcAccel(accel.ax);
      float ay = accel.calcAccel(accel.ay);
      float az = accel.calcAccel(accel.az);
      logInfo("ax=%f, ay=%f, az=%f");
    }
#endif

    // active period
    sleep_wake_rtc_or_interrupt(sleep_duration);
  }

  return 0;
}
