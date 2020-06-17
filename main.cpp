/*
 * Created Date: Monday, May 11th 2020, 11:16:18 am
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

#include "main.h"
#include "RadioEvent.h"
#include "adis16210.h"
#include "configure.h"
#include "dot_util.h"
#include "mpu9250.h"
#include "settings_mpu9250.h"
#include "temp_volt.h"

mDot *dot = NULL;
Serial pc(USBTX, USBRX, 115200);
CayenneLPP payload(MAX_MSG_SIZE);
ConfigFile *flash_config = NULL;

enum class ActionType {
  SAMPLE_NONE_SLEEP_DUR = 1,
  SAMPLE_NONE_SLEEP_DUR_IRQ = 2,
  SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT = 3,
  SAMPLE_ACC_SLEEP_DUR_IRQ = 4,
  SAMPLE_NONE_SLEEP_DUR_SEND_ACC = 5
};

ActionType &operator++(ActionType &f) {
  switch (f) {
  case ActionType::SAMPLE_NONE_SLEEP_DUR:
    return f = ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
  case ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ:
    return f = ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT;
  case ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT:
    return f = ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ;
  case ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ:
    return f = ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC;
  case ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC:
    return f = ActionType::SAMPLE_NONE_SLEEP_DUR;
  }
}

void period_check(ActionType *mode, uint32_t *sleep_duration);

// main() runs in its own thread in the OS
int main() {
  RadioEvent
      events; // Custom event handler for automatically displaying RX data
  lora::ChannelPlan_EU868 plan;
  dot = mDot::getInstance(&plan);
  MBED_ASSERT(dot);
  dot->setEvents(&events); // attach the custom events handler

  // make sure library logging is turned on
  dot->setLogLevel(mts::MTSLog::DEBUG_LEVEL);

  if (!dot->getStandbyFlag() && !dot->getPreserveSession()) {
    // dot->resetConfig(); // start from a well-known state
    // dot->resetNetworkSession();
    lora_initialise();
  }

  display_config();
  flash_config = ConfigFile::getInstance();
  configure_check();

  Imu accel(/* flash_config->get_accel_lp_threshold()*/ 100,
            /* flash_config->get_accel_lp_frequency()*/ 5,
            flash_config->get_accel_low_pass_filter(),
            flash_config->get_accel_sample_rate(), ACCEL_FSR);

  accel.setup();

  TiltSensor inclin(flash_config->get_tilt_measurement_period());
  inclin.turn_on();
  inclin.setup();
  inclin.setup_alarms(flash_config->get_accel_lp_threshold());
  inclin.turn_off();

  TempVolt meta_sensor;

  uint32_t sleep_duration;
  int active_period_id = 3;
  ActionType mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
  unsigned char count;

  while (true) {
    if (meta_sensor.external_power_available())
      dot->setLogLevel(mts::MTSLog::INFO_LEVEL);
    else
      dot->setLogLevel(mts::MTSLog::NONE_LEVEL);

    payload.reset();

    // join network if not joined
    if (!dot->getNetworkJoinStatus()) {
      join_network();
    }

    // period_check(&mode, &sleep_duration);
    sleep_duration = 20;
    logInfo("period mode:%d, sleep dur:%d, interrupt:%d", mode, sleep_duration,
            accel.is_wake_on_motion());

    switch (mode) {
    case ActionType::SAMPLE_NONE_SLEEP_DUR:
      accel.sleep();
      inclin.turn_off();
      break;

    case ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ:
      accel.wake();
      accel.lp_motion_interrupt(true);
      inclin.turn_off();
      break;

    case ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT:
      inclin.turn_on();
      inclin.start_measurement();
      inclin.turn_off();
      payload.addTilt(ROLL_CH, inclin.roll);
      payload.addTilt(PITCH_CH, inclin.pitch);
      meta_sensor.update();
      payload.addTemperature(TEMPERATURE_CH, meta_sensor.temperature);
      payload.addVoltage(BATT_VOLT_CH, meta_sensor.batt_voltage);
      payload.addPeriod(PERIOD_ID_CH, active_period_id);
      send_data(payload.getBuffer(), payload.getSize());
      accel.wake();
      accel.lp_motion_interrupt(true);
      break;

    case ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ:
      accel.wake();
      accel.lp_motion_interrupt(false);
      accel.start_measurement();
      accel.lp_motion_interrupt(true);
      inclin.turn_off();
      break;

    case ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC:
      payload.addAccelerometer(ACCEL_MEAN_CH, accel.ax_mean, accel.ay_mean,
                               accel.az_mean);
      payload.addAccelerometer(ACCEL_SD_CH, accel.ax_sd, accel.ay_sd,
                               accel.az_sd);
      payload.addPeriod(PERIOD_ID_CH, active_period_id);
      payload.addCounts(COUNTS_CH, accel.activation_counts);
      send_data(payload.getBuffer(), payload.getSize());
      accel.sleep();
      inclin.turn_off();
      break;

    default:
      break;
    }

    switch (mode) {
    case ActionType::SAMPLE_NONE_SLEEP_DUR:
    case ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC:
      sleep_wake_rtc_only(sleep_duration);
      break;

    case ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ:
    case ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT:
    case ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ:
      sleep_wake_rtc_or_interrupt(sleep_duration);
      // sleep_wake_interrupt_only();
      break;
    }

    ++mode;
  }

  return 0;
}

enum class active_period_f {
  _inactive = -1,
  _period_mid = 0,
  _period_start = 1,
  _period_end = 2
};

void period_check(ActionType *mode, uint32_t *sleep_duration) {

  const int HOUR_IN_MIN = 60, MIN_IN_SEC = 60;
  const int PERIOD_MARGIN_MIN = 2;

  uint16_t start, end;
  uint8_t active_period_id;
  active_period_f period_section = active_period_f::_inactive;

  time_t epoch_seconds = time(NULL);
  if (epoch_seconds == (time_t)-1) {
    // error getting time, cant decide which period we are in
    *mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
    *sleep_duration = 30 * MIN_IN_SEC;
    return;
  }

  tm *now_time = localtime(&epoch_seconds);
  uint16_t now_minutes = now_time->tm_hour * HOUR_IN_MIN + now_time->tm_min;

  for (int id = 0; id < 4; id++) {
    flash_config->get_active_period(id, &start, &end);
    if (now_minutes < start) {
      // inactive period
      *sleep_duration = (start - now_minutes) * MIN_IN_SEC;
      *mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
      return;
    }

    if (now_minutes >= start && now_minutes <= end) {
      // active period
      // 2min check for start/end of an active period
      if (now_minutes <= start + PERIOD_MARGIN_MIN) {
        period_section = active_period_f::_period_start;
      } else if (now_minutes >= end - PERIOD_MARGIN_MIN) {
        period_section = active_period_f::_period_end;
      } else {
        period_section = active_period_f::_period_mid;
      }

      bool join_success = dot->getNetworkJoinStatus();

      switch (period_section) {
      case active_period_f::_period_start:
        *sleep_duration = (end - now_minutes - 1) * MIN_IN_SEC;
        *mode = join_success ? ActionType::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT
                             : ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
        return;

      case active_period_f::_period_mid:
        *sleep_duration = (end - now_minutes - 1) * MIN_IN_SEC;
        *mode = join_success ? ActionType::SAMPLE_ACC_SLEEP_DUR_IRQ
                             : ActionType::SAMPLE_NONE_SLEEP_DUR_IRQ;
        return;

      case active_period_f::_period_end:
        *sleep_duration = (start - now_minutes + 1) * MIN_IN_SEC;
        *mode = join_success ? ActionType::SAMPLE_NONE_SLEEP_DUR_SEND_ACC
                             : ActionType::SAMPLE_NONE_SLEEP_DUR;
        return;

      default:
        logError("invalid active section");
        break;
      }
    }
  }

  uint16_t last_end, first_start;
  flash_config->get_active_period(3, &start, &last_end);
  flash_config->get_active_period(0, &first_start, &end);

  if (now_minutes > last_end) {
    *sleep_duration = (first_start - now_minutes + 1) * MIN_IN_SEC;
    *mode = ActionType::SAMPLE_NONE_SLEEP_DUR;
  }
  return;
}
