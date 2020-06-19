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

const uint8_t NET_ID[] = {0x9F, 0xBC, 0x67, 0x31, 0x92, 0x9D, 0x5B, 0xCB};
const uint8_t NET_KEY[] = {0xFC, 0x94, 0x3D, 0xD4, 0xAD, 0x99, 0x92, 0x70,
                           0x6D, 0x91, 0xB1, 0x32, 0x29, 0xBC, 0xDD, 0x96};
const lora::NetworkType NET_TYPE = lora::PRIVATE_LORAWAN;
const uint8_t JOIN_DELAY = 5;
const uint8_t ACK_EN = 0;
const bool ADR_EN = true;
const bool DEEPSLEEP_EN = false;

#endif