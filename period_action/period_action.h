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
#include "main.h"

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

  virtual int get_current_time_in_mins(uint16_t *now_minutes) {
    time_t epoch_seconds = time(NULL);
    if (epoch_seconds == (time_t)-1) {
      logError("error checking period");
      mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
      sleep_duration = 30 * MIN_IN_SEC;
      return -1;
    }

    tm *now_time = localtime(&epoch_seconds);
    *now_minutes = now_time->tm_hour * HOUR_IN_MIN + now_time->tm_min;
    return 0;
  }

  virtual bool get_join_status() { return dot->getNetworkJoinStatus(); }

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

  PeriodAction() {
    for (int i = 0; i < 4; i++)
      periods[i] = flash_config->get_active_period(i);
  }

  virtual void print_periods() {
    for (int i = 0; i < 4; i++) {
      logInfo("Active Period %d --------- %d-%dmins", i, periods[i].start_time,
              periods[i].end_time);
    }
  }

  virtual void period_check() {
    period_id = -1;
    active_period_f period_section = active_period_f::_inactive;
    uint16_t now_minutes;

    if (get_current_time_in_mins(&now_minutes))
      return;

    logInfo("current time in minutes:%d", now_minutes);

    for (int id = 0; id < 4; id++) {
      if (now_minutes < periods[id].start_time) {
        // inactive period
        sleep_duration = (periods[id].start_time - now_minutes) * MIN_IN_SEC;
        mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
        return;
      }

      if (now_minutes >= periods[id].start_time &&
          now_minutes <= periods[id].end_time) {
        // active period
        period_id = id;
        // 2min check for start/end of an active period
        if (now_minutes <= periods[id].start_time + PERIOD_MARGIN_MIN) {
          period_section = active_period_f::_period_start;
        } else if (now_minutes >= periods[id].end_time - PERIOD_MARGIN_MIN) {
          period_section = active_period_f::_period_end;
        } else {
          period_section = active_period_f::_period_mid;
        }

        bool join_success = get_join_status();

        switch (period_section) {
        case active_period_f::_period_start:
          sleep_duration =
              (periods[id].end_time - now_minutes - 1) * MIN_IN_SEC;
          mode = join_success ? ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT
                              : ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
          return;

        case active_period_f::_period_mid:
          sleep_duration =
              (periods[id].end_time - now_minutes - 1) * MIN_IN_SEC;
          mode = join_success ? ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ
                              : ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
          return;

        case active_period_f::_period_end:
          if (id < 3)
            sleep_duration =
                (periods[id + 1].start_time - now_minutes + 1) * MIN_IN_SEC;
          else
            sleep_duration =
                (24 * HOUR_IN_MIN - now_minutes + periods[0].start_time + 1) *
                MIN_IN_SEC;

          mode = join_success ? ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC
                              : ActionType::SAMPLE_NONE_SLEEP_DUR;
          return;

        default:
          logError("invalid active section");
          break;
        }
      }
    }

    if (now_minutes > periods[3].end_time) {
      sleep_duration =
          (24 * HOUR_IN_MIN - now_minutes + periods[0].start_time + 1) *
          MIN_IN_SEC;
      mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
    }
    return;
  }
};

class PeriodActionMock : public PeriodAction {
private:
#define CASE_COUNT 38

  uint16_t now_minutes_list[CASE_COUNT] = {
      0,   1,   2,    58,   59,   60,   61,   62,   358,  359,  360,  361, 362,
      418, 419, 420,  421,  422,  718,  719,  720,  721,  722,  778,  779, 780,
      781, 782, 1078, 1079, 1080, 1081, 1082, 1138, 1139, 1140, 1141, 1142};

  int index = 0;

  int get_current_time_in_mins(uint16_t *now_minutes) {
    *now_minutes = now_minutes_list[index];

    index++;
    index = index % 38;

    return 0;
  }

  bool get_join_status() { return true; }

public:
  PeriodActionMock() {
    // 0-60; 360-420 ;720-780 ;1080-1140
    for (int i = 0; i < 4; i++) {
      periods[i].start_time = i * 6 * HOUR_IN_MIN;
      periods[i].end_time = (i * 6 + 1) * HOUR_IN_MIN;
    }
  }

  void run() {
    print_periods();
    for (int i = 0; i < CASE_COUNT; i++) {
      period_check();
      logInfo("sleep dur:%d, mode=%d, id=%d", sleep_duration / 60, mode,
              period_id);
    }
  }
};
#endif // PERIOD_ACTION_H
