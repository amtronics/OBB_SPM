/*
 * Created Date: Tuesday, May 19th 2020, 11:52:07 am
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified:
 * Modified By:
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
#ifndef CH_MAPPING_H
#define CH_MAPPING_H

#include "CayenneLPP.h"

/*
 1             Accel       x, y, z accel mean (0.001G)
 2             Accel       x, y, z accel standard deviation (0.001G)
 3             temp.       roll value (0.1 degrees)
 4             temp.       pitch value (0.1 degress)
 5             temp.       temperature (0.1 degrees celcius)
 6             AIn         battery volts (0.01 volts)
 7             DigIn       Active Period ID
 8             DigIn       Activation Counts
*/

#define ACCEL_MEAN_CH 1
#define ACCEL_SD_CH 2
#define ROLL_CH 3
#define PITCH_CH 4
#define TEMPERATURE_CH 5
#define BATT_VOLT_CH 6
#define PERIOD_ID 7
#define COUNTS 8

#define STATIC_MSG_SIZE (2 + 2 + 2 + 2 + 1)
#define DYNAMIC_MSG_SIZE (6 + 6 + 1 + 1)

#define MAX_MSG_SIZE DYNAMIC_MSG_SIZE

#endif // CH_MAPPING_H