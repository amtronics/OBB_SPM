/*
 * Created Date: Tuesday, May 19th 2020, 1:10:11 pm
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
#ifndef SETTINGS_COMMON_H
#define SETTINGS_COMMON_H

#define HOUR_IN_SECONDS 3600

struct active_period_t {
  unsigned long start_time;
  unsigned long end_time;
};

const bool DEEPSLEEP_EN = true;
const active_period_t active_period_1 = {.start_time = 0,
                                         .end_time = HOUR_IN_SECONDS};

const active_period_t active_period_2 = {.start_time = 6 * HOUR_IN_SECONDS,
                                         .end_time = 7 * HOUR_IN_SECONDS};

const active_period_t active_period_3 = {.start_time = 12 * HOUR_IN_SECONDS,
                                         .end_time = 13 * HOUR_IN_SECONDS};

const active_period_t active_period_4 = {.start_time = 18 * HOUR_IN_SECONDS,
                                         .end_time = 19 * HOUR_IN_SECONDS};

#endif // SETTINGS_COMMON_H
