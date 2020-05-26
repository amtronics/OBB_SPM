/*
 * Created Date: Monday, May 11th 2020, 1:51:09 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Fri May 22 2020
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

#ifndef __DOT_UTIL_H__
#define __DOT_UTIL_H__

#include "ChannelPlans.h"
#include "MTSLog.h"
#include "MTSText.h"
#include "mDot.h"
#include "main.h"
#include "mbed.h"


extern mDot *dot;

void lora_initialise();

void update_ota_config_id_key(const uint8_t *network_id,
                              const uint8_t *network_key,
                              uint8_t frequency_sub_band,
                              const lora::NetworkType public_network,
                              const uint8_t ack);

void update_network_link_check_config(uint8_t link_check_count,
                                      uint8_t link_check_threshold);

int join_network();

void display_config();

void sleep_wake_rtc_only(bool deepsleep);

void sleep_wake_interrupt_only(bool deepsleep);

void sleep_wake_rtc_or_interrupt(bool deepsleep);

void sleep_save_io();

void sleep_configure_io();

void sleep_restore_io();

int send_data(std::vector<uint8_t> data);

#endif
