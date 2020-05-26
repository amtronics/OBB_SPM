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

  int join_success;
  while (true) {

    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_success = !join_network();
    }

    if (join_success) {
      // make payload and send
    } else {
      // sleep
    }

    int active_period_id;
    uint32_t sleep_duration;

    flash_config.active_period_check(&active_period_id, &sleep_duration);

    // ONLY ONE of the three functions below should be uncommented depending on
    // the desired wakeup method
    // sleep_wake_rtc_only(deep_sleep);
    // sleep_wake_interrupt_only(deep_sleep);
    // sleep_wake_rtc_or_interrupt(true);
  }

  return 0;
}