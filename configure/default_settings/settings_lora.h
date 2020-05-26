/*
 * Created Date: Monday, May 11th 2020, 12:32:47 pm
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

#ifndef __SETTINGS_LORA_H__
#define __SETTINGS_LORA_H__

#include "mDot.h"
#include "mbed.h"

const uint8_t NET_ID[] = {0x6C, 0x4E, 0xEF, 0x66, 0xF4, 0x79, 0x86, 0xA6};
const uint8_t NET_KEY[] = {0x1F, 0x33, 0xA1, 0x70, 0xA5, 0xF1, 0xFD, 0xA0,
                           0xAB, 0x69, 0x7A, 0xAE, 0x2B, 0x95, 0x91, 0x6B};
const lora::NetworkType NET_TYPE = lora::PRIVATE_LORAWAN;
const uint8_t JOIN_DELAY = 5;
const uint8_t ACK_EN = 0;
const bool ADR_EN = true;
const bool DEEPSLEEP_EN = true;

#endif