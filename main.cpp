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

mDot *dot = NULL;
Serial pc(USBTX, USBRX, 115200);
ConfigFile flash_config;
CayenneLPP payload(MAX_MSG_SIZE);

// main() runs in its own thread in the OS
int main() {
  // Custom event handler for automatically displaying RX data
  RadioEvent events;

  configure_check(); // Get new/ or load existing configuration
  mts::MTSLog::setLogLevel(mts::MTSLog::NONE_LEVEL);

  lora::ChannelPlan *plan = new lora::ChannelPlan_EU868();
  dot = mDot::getInstance(plan);

  // attach the custom events handler
  dot->setEvents(&events);

  if (!dot->getStandbyFlag() && !dot->getPreserveSession()) {
    lora_initialise();
    display_config();
  }

  int join_success, period_check_success;
  int process_payload_f = false;
  int active_period_id;
  uint32_t sleep_duration;

  while (true) {

    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_success = !join_network();
    }

    period_check_success =
        !flash_config.active_period_check(&active_period_id, &sleep_duration);

    if (period_check_success) {
      if (join_success) {
        if (active_period_id < 0) {
          // inactive period
          sleep_wake_rtc_only(sleep_duration);
        } else {
          // all is good, process Payload
          process_payload_f = true;
        }
      } else {
        // cannot join. Sleep till start of next period
        sleep_wake_rtc_only(sleep_duration);
      }
    } else {
      // dont know the time, just sleep for an hour
      sleep_wake_rtc_only(3600);
    }

    if (!process_payload_f)
      continue;

    // Process Payload here
    // Send Payload here

    // active period
    sleep_wake_rtc_or_interrupt(sleep_duration);
  }

  return 0;
}