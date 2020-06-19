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
#include "period_action.h"
#include "settings_mpu9250.h"
#include "temp_volt.h"

mDot *dot = NULL;
Serial pc(USBTX, USBRX, 115200);
CayenneLPP payload(MAX_MSG_SIZE);
ConfigFile *flash_config = NULL;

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

  flash_config = ConfigFile::getInstance();
  configure_check();
  display_config();

  Imu accel(flash_config->get_accel_lp_threshold(),
            flash_config->get_accel_lp_frequency(),
            flash_config->get_accel_low_pass_filter(),
            flash_config->get_accel_sample_rate(), ACCEL_FSR);

  accel.setup();

  TiltSensor inclin(flash_config->get_tilt_measurement_period());
  inclin.turn_on();
  inclin.setup();
  inclin.setup_alarms(flash_config->get_accel_lp_threshold());
  inclin.turn_off();

  TempVolt meta_sensor;
  PeriodActionMock pa;
  pa.run();
  exit(1);
  // PeriodAction pa;
  // pa.print_periods();

  uint32_t sleep_duration;
  int8_t active_period_id;
  PeriodAction::ActionType mode = PeriodAction::SAMPLE_NONE_SLEEP_DUR;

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

    pa.period_check();
    mode = pa.mode;
    sleep_duration = pa.sleep_duration;
    active_period_id = pa.period_id;

    logInfo("period mode:%d, sleep dur:%d, period_id=%d, interrupt:%d", mode,
            sleep_duration, active_period_id, accel.is_wake_on_motion());

    switch (mode) {
    case PeriodAction::SAMPLE_NONE_SLEEP_DUR:
      accel.sleep();
      inclin.turn_off();
      break;

    case PeriodAction::SAMPLE_NONE_SLEEP_DUR_IRQ:
      accel.wake();
      accel.lp_motion_interrupt(true);
      inclin.turn_off();
      break;

    case PeriodAction::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT:
      inclin.turn_on();
      while (inclin.start_measurement()) {
        inclin.turn_off();
        sleep_wake_rtc_only(5);
        inclin.turn_on();
      }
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

    case PeriodAction::SAMPLE_ACC_SLEEP_DUR_IRQ:
      accel.wake();
      accel.lp_motion_interrupt(false);
      accel.start_measurement();
      accel.lp_motion_interrupt(true);
      inclin.turn_off();
      break;

    case PeriodAction::SAMPLE_NONE_SLEEP_DUR_SEND_ACC:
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
    case PeriodAction::SAMPLE_NONE_SLEEP_DUR:
    case PeriodAction::SAMPLE_NONE_SLEEP_DUR_SEND_ACC:
      sleep_wake_rtc_only(sleep_duration);
      break;

    case PeriodAction::SAMPLE_NONE_SLEEP_DUR_IRQ:
    case PeriodAction::SAMPLE_TILT_SLEEP_DUR_IRQ_SEND_TILT:
    case PeriodAction::SAMPLE_ACC_SLEEP_DUR_IRQ:
      sleep_wake_rtc_or_interrupt(sleep_duration);
      // sleep_wake_interrupt_only();
      break;

    default:
      break;
    }

    //++mode;
  }

  return 0;
}
