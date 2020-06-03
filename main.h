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
#include "adis16210.h"
#include "ch_mapping.h"
#include "config_file.h"
#include "mDot.h"
#include "mbed.h"
#include "mpu9250.h"

// +--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+
// | Period Check |              |              |              |              |              |              |              |              |              |
// +--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+
// | success      |              |              |              |              |              |              |              | failure      |              |
// | active       |              |              |              |              |              | inactive     |              |              |              |
// | start        |              | mid          |              | end          |              |              |              |              |              |
// | Join Success | Join Failure | Join Success | Join Failure | Join Success | Join Failure | Join Success | Join Failure | Join Success | Join Failure |
// | 4            | 3            | 5            | 3            | 6            | 2            | 2            | 2            | 1            | 1            |
// +--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+--------------+
/*
1) 	rtc Sleep for 1 hour, don’t sample anyhing
2)	rtc sleep for sleep_duration, don’t sample anything
3)	enable accel low power mode
	  rtc+interrupt sleep for sleep_duration
4)	Sample Tilt, Send tilt
	  enable accel low power mode
	  disable tilt sensor
	  rtc+interrupt sleep for sleep_duration
5)	sample accel SD&MEAN
	  rtc+interrupt sleep for sleep_duration
6)	send accel SD&MEAN
	  disable accel sensor
	  rtc sleep for sleep_duration, don’t sample anything
 */
 
extern Serial pc;
extern ConfigFile *flash_config;
extern mDot *dot;
extern CayenneLPP payload;
extern Imu accel;
extern TiltSensor tilt;

#endif // MAIN_H
