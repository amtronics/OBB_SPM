/*
 * Created Date: Friday, May 22nd 2020, 1:25:35 pm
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
#ifndef MAIN_H
#define MAIN_H

#include "CayenneLPP.h"
#include "ChannelPlans.h"
#include "MTSLog.h"
#include "ch_mapping.h"
#include "config_file.h"
#include "mDot.h"
#include "mbed.h"
#include "mpu9250.h"

extern Serial pc;
extern ConfigFile *flash_config;
extern mDot *dot;
extern CayenneLPP payload;
extern Imu accel;

#endif // MAIN_H
