#include "period_action.h"
#include "main.h"

int PeriodAction::get_current_time_in_mins(uint16_t *now_minutes) {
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

bool PeriodAction::get_join_status() { return dot->getNetworkJoinStatus(); }

PeriodAction::PeriodAction() {
  for (int i = 0; i < 4; i++)
    periods[i] = flash_config->get_active_period(i);
}

void PeriodAction::print_periods() {
  for (int i = 0; i < 4; i++) {
    logInfo("Active Period %d --------- %d-%dmins", i, periods[i].start_time,
            periods[i].end_time);
  }
}

void PeriodAction::period_check() {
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
        sleep_duration = (periods[id].end_time - now_minutes - 1) * MIN_IN_SEC;
        mode = join_success ? ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT
                            : ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
        return;

      case active_period_f::_period_mid:
        sleep_duration = (periods[id].end_time - now_minutes - 1) * MIN_IN_SEC;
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

PeriodActionMock::PeriodActionMock() {
  // 0-60; 360-420 ;720-780 ;1080-1140
  for (int i = 0; i < 4; i++) {
    periods[i].start_time = i * 6 * HOUR_IN_MIN;
    periods[i].end_time = (i * 6 + 1) * HOUR_IN_MIN;

    for (int j = -4; j <= 4; j = j + 2) {
      now_minutes_list[11 * i + (j / 2 + 2)] =
          periods[i].start_time + j > 0 ? periods[i].start_time + j : 0;
      now_minutes_list[11 * i + (j / 2 + 8)] =
          periods[i].end_time + j < 0xFFFF ? periods[i].end_time + j : 0xFFFF;
    }

    now_minutes_list[11 * i + 5] =
        (periods[i].start_time + periods[i].end_time) / 2;
  }
}

bool PeriodActionMock::get_join_status() { return (index % 2); }

int PeriodActionMock::get_current_time_in_mins(uint16_t *now_minutes) {
  *now_minutes = now_minutes_list[index];

  index++;
  index = index % 38;

  return 0;
}

void PeriodActionMock::run() {
  print_periods();
  for (int i = 0; i < 44; i++) {
    period_check();
    logInfo("sleep dur:%d, mode=%d, id=%d, join_status=%d", sleep_duration / 60,
            mode, period_id, get_join_status());
  }
}