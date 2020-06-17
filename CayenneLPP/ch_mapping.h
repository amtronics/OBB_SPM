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
 8             Illumin     Activation Counts
*/

#define ACCEL_MEAN_CH 1
#define ACCEL_SD_CH 2
#define ACCEL_SIZE (LPP_ACCELEROMETER_SIZE + 2)

#define ROLL_CH 3
#define PITCH_CH 4
#define TILT_SIZE (LPP_TEMPERATURE_SIZE + 2)

#define TEMPERATURE_CH 5
#define TEMPERATURE_SIZE (LPP_TEMPERATURE_SIZE + 2)

#define BATT_VOLT_CH 6
#define VOLT_SIZE (LPP_VOLTAGE_SIZE + 2)

#define PERIOD_ID_CH 7
#define ID_SIZE (LPP_DIGITAL_INPUT_SIZE + 2)

#define COUNTS_CH 8
#define COUNTS_SIZE (LPP_LUMINOSITY_SIZE + 2)

#define STATIC_MSG_SIZE                                                        \
  (TILT_SIZE + TILT_SIZE + TEMPERATURE_SIZE + VOLT_SIZE + ID_SIZE)

#define DYNAMIC_MSG_SIZE (ACCEL_SIZE + ACCEL_SIZE + ID_SIZE + COUNTS_SIZE)

#if DYNAMIC_MSG_SIZE > STATIC_MSG_SIZE
#define MAX_MSG_SIZE DYNAMIC_MSG_SIZE
#else
#define MAX_MSG_SIZE STATIC_MSG_SIZE
#endif

#endif // CH_MAPPING_H
