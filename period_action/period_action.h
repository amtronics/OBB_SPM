/*
 * Created Date: Friday, June 19th 2020, 12:49:24 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Fri Jun 19 2020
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
#ifndef PERIOD_ACTION_H
#define PERIOD_ACTION_H

#include "config_file.h"

class PeriodAction {
protected:
  const int HOUR_IN_MIN = 60, MIN_IN_SEC = 60;
  const int PERIOD_MARGIN_MIN = 2;

  active_period_t periods[4];
  enum class active_period_f {
    _inactive = -1,
    _period_mid = 0,
    _period_start = 1,
    _period_end = 2
  };

  virtual int get_current_time_in_mins(uint16_t *now_minutes);
  virtual bool get_join_status();

public:
  enum ActionType {
    INVALID = 0,
    SAMPLE_NONE_SLEEP_DUR = 1,
    SAMPLE_NONE_SLEEP_DUR_IRQ = 2,
    SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT = 3,
    SAMPLE_ACC_SLEEP_DUR_IRQ = 4,
    SAMPLE_NONE_SLEEP_DUR_SEND_ACC = 5
  };

  ActionType mode;
  uint32_t sleep_duration;
  int8_t period_id;

  PeriodAction();
  virtual void print_periods();
  virtual void period_check();
};

/**
 * Use this function to test PeriodAction class
 */
class PeriodActionMock : public PeriodAction {
private:
  uint16_t now_minutes_list[44];

  int index = 0;
  int get_current_time_in_mins(uint16_t *now_minutes);
  bool get_join_status();

public:
  PeriodActionMock();
  void run();
};

#endif // PERIOD_ACTION_H
