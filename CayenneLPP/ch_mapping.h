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
*/

#define accel_mean 1
#define accel_sd 2
#define roll 3
#define pitch 4
#define temperature 5
#define battery_voltage 6

#endif // CH_MAPPING_H
