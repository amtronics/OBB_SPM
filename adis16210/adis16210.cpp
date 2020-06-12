/*
 * Created Date: Monday, June 1st 2020, 5:18:51 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Tue Jun 02 2020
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

#include "adis16210.h"

/* Inclinometer Registers */
#define INC_FLASH_CNT 0x00
// 2	R	Diagnostics,	flash	write	counter	(16-bit	binary)
#define INC_SUPPLY_OUT 0x02
//	2	R	Output,	power	supply
#define INC_XACCL_OUT 0x04
//	2	R	Output,	x-axis	acceleration	Table9
#define INC_YACCL_OUT 0x06
//	2	R	Output,	y-axis	acceleration
#define INC_ZACCL_OUT 0x08
//	2	R	Output,	z-axis	acceleration
#define INC_TEMP_OUT 0x0A
//	2	R	Output,	internal	temperature
#define INC_XINCL_OUT 0x0C
//	2	R	Output,	±180°	x-axis	inclination
#define INC_YINCL_OUT 0x0E
//	2	R	Output,	±180°	y-axis	inclination
#define INC_ZINCL_OUT 0x10
//	2	R	Output,	±180°	z-axis	inclination
#define INC_XACCL_NULL 0x12
//	2	R/W	Calibration,	x-axis	acceleration	offset	null
#define INC_YACCL_NULL 0x14
//	2	R/W	Calibration,	y-axis	acceleration	offset	null
#define INC_ZACCL_NULL 0x16
//	2	R/W	Calibration,	z-axis	acceleration	offset	null
#define INC_X_ALIGN_REF 0x18
//	2	R	Calibration,	x-axis	alignment	reference
#define INC_Y_ALIGN_REF 0x1A
//	2	R	Calibration,	y-axis	alignment	reference
#define INC_Z_ALIGN_REF 0x1C
//	2	R	Calibration,	z-axis	alignment	reference
#define INC_ALM_MAG_X 0x20
//	2	R/W	Alarm,	x-axis	amplitude	threshold
#define INC_ALM_MAG_Y 0x22
//	2	R/W	Alarm,	y-axis	amplitude	threshold
#define INC_ALM_MAG_Z 0x24
//	2	R/W	Alarm,	z-axis	amplitude	threshold
#define INC_ALM_MAG_S 0x26
//	2	R/W	Alarm,	system	alarm	threshold
#define INC_ALM_SMPL_X 0x28
//	2	R/W	Alarm,	x-axis	sample	period
#define INC_ALM_SMPL_Y 0x2A
//	2	R/W	Alarm,	y-axis	sample	period
#define INC_ALM_SMPL_Z 0x2C
//	2	R/W	Alarm,	z-axis	sample	period
#define INC_ALM_CTRL 0x2E
//	2	R/W	Operation,	alarm	control
#define INC_GPIO_CTRL 0x32
//	2	R/W	Operation,	general	I/O	configuration and data
#define INC_MSC_CTRL 0x34
//	2	R/W	Operation,	orientation	mode
#define INC_DIO_CTRL 0x36
//	2	R/W	Operation,	digital	I/O	configuration and data
#define INC_AVG_CNT 0x38
//	2	R/W	Operation,	decimation	filter	configuration
#define INC_SLP_CNT 0x3A
//	2	R/W	Operation,	sleep	count
#define INC_DIAG_STAT 0x3C
//	2	R	Diagnostics,	system	status	register
#define INC_GLOB_CMD 0x3E
//	2	W	Operation,	system	command	register
#define INC_LOT_ID1 0x52
//	2	R	Lot	identification,	Code	1
#define INC_LOT_ID2 0x54
//	2	R	Lot	identification,	Code	2
#define INC_PROD_ID 0x56
//	2	R	Production	identification	number
#define INC_SERIAL_NUM 0x58
//	2	R	Serial	number
#define INC_XACCL_BIAS 0x70
//	2	R/W	Calibration,	x-axis	accelerometer internal	bias
#define INC_YACCL_BIAS 0x72
//	2	R/W	Calibration,	y-axis	accelerometer internal	bias
#define INC_ZACCL_BIAS 0x74
//	2	R/W	Calibration,	z-axis	accelerometer internal	bias

TiltSensor::TiltSensor(uint16_t sample_duration)
    : spi(SPI_MOSI, SPI_MISO, SPI_SCK, SPI_NSS, use_gpio_ssel),
      vdd1(PA_13, PIN_INPUT, PullNone, 0), vdd2(PA_14, PIN_INPUT, PullNone, 0),
      data_ready(PB_3) {

  logInfo("Tilt Sensor called with dur=%d", sample_duration);

  spi.format(16, 3);
  spi.frequency(1000000);
  _sample_duration = sample_duration;

  data_rdy_flag = false;
  sample_count = 0;

  data_ready.fall(callback(this, &TiltSensor::update_tilt_isr));
  data_ready.disable_irq();
}

uint16_t TiltSensor::write(bool _rw, uint8_t reg_addr, uint8_t data) {
  adis_command_t cmd;
  cmd._rw = (int)_rw;
  cmd.cmd_data = data;
  cmd.reg_addr = reg_addr;
  spi.select();
  uint16_t rx_data = spi.write(cmd.full);
  spi.deselect();
  wait_us(50);
  return rx_data;
}

uint16_t TiltSensor::read_register(uint8_t reg_addr) {
  this->write(0, reg_addr);
  uint16_t rx_data = this->write(0, 0);
  // logTrace("SPI reg 0x%X= 0x%X", reg_addr, rx_data);

  return (rx_data); // dummy write
}

void TiltSensor::write_word(uint8_t reg_addr, uint16_t data) {

  diag_stat_t dta;
  dta.full = data;

  write(1, reg_addr, dta.low_byte);
  write(1, reg_addr + 1, dta.high_byte);
}

void TiltSensor::turn_off() {
  vdd1.input();
  vdd2.input();
}

void TiltSensor::turn_on() {
  vdd1.output();
  vdd2.output();

  vdd1 = 1;
  vdd2 = 1;
  ThisThread::sleep_for(200); // 156ms quoted on datasheet
}

int TiltSensor::test_connection() {
  uint16_t prod_id = this->read_register(INC_PROD_ID);
  return (INC_ID == prod_id);
}

void TiltSensor::setup() {
  int flash_save_required = false;

  MBED_ASSERT(test_connection());
  logDebug("ADIS16210 present");

  // software reset
  this->write(1, INC_GLOB_CMD, _soft_reset);
  ThisThread::sleep_for(100);
  logDebug("tilt soft reset");

  // self test
  this->write(1, INC_GLOB_CMD, _self_test);
  ThisThread::sleep_for(100);

  // flash memory test
  this->write(1, INC_GLOB_CMD, _flash_test);
  ThisThread::sleep_for(100);

  // DIO1 Configuration
  // DIO1 active low, data ready
  if (flash_save_required || this->read_register(INC_DIO_CTRL) != 0x04) {
    this->write(1, INC_DIO_CTRL, 0x04);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_DIO_CTRL) == 0x04);

  // Orientation
  // Z-Axis gravity vector, polarity positive (antenna pointing up), 2 axes mode
  if (flash_save_required || this->read_register(INC_MSC_CTRL) != 0x0002) {
    this->write_word(INC_MSC_CTRL, 0x0002);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_MSC_CTRL) == 0x0002);

  // digital filtering
  // AVG_CNT value m=5 n=32 averages fs=16Hz (table 23)
  if (flash_save_required || this->read_register(INC_AVG_CNT) != 0x05) {
    this->write(1, INC_AVG_CNT, 0x05);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_AVG_CNT) == 0x05);

  // save settings to flash
  if (flash_save_required) {
    this->write(1, INC_GLOB_CMD, _save_to_flash);
    logDebug("ADIS16210 configuration saved to flash");
  }
  ThisThread::sleep_for(100);

  diag_stat_t diag;
  diag.full = this->read_register(INC_DIAG_STAT);
  diag.data_ready = 0;
  if (diag.low_byte) {
    logError("tilt sensor DIAG_STAT= 0x%x", diag.full);
  }

  MBED_ASSERT(!diag.flash_test);
  MBED_ASSERT(!diag.self_test);
  MBED_ASSERT(!diag.vdd_too_high);
  // MBED_ASSERT(!diag.vdd_too_low);
}

/*
 * @param [In] alarm_threshold: alarm thershold in milli g's
 */
void TiltSensor::setup_alarms(uint16_t alarm_threshold) {
  int flash_save_required = false;
  uint16_t threshold = roundf(alarm_threshold * 16.384);

  // clear diag_status
  // this->write(1, INC_GLOB_CMD, _clear_diag_stat);

  /***************************** ALARM CONTROL ****************************/
  // X,y,z accel, dynamic alarms, more than threshold
  if (flash_save_required || this->read_register(INC_ALM_CTRL) != 0x7707) {
    write_word(INC_ALM_CTRL, 0x7707);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_CTRL) == 0x7707);

  /***************************** Number of Samples for Alarm trigger ********/
  // 1 sample for x,y,z
  if (flash_save_required || this->read_register(INC_ALM_SMPL_X) != 1) {
    this->write(1, INC_ALM_SMPL_X, 1);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_SMPL_X) == 1);
  if (flash_save_required || this->read_register(INC_ALM_SMPL_Y) != 1) {
    this->write(1, INC_ALM_SMPL_Y, 1);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_SMPL_Y) == 1);
  if (flash_save_required || this->read_register(INC_ALM_SMPL_Z) != 1) {
    this->write(1, INC_ALM_SMPL_Z, 1);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_SMPL_Z) == 1);

  /***************************** Alarm magnutude **********************/
  if (flash_save_required || this->read_register(INC_ALM_MAG_X) != threshold) {
    write_word(INC_ALM_MAG_X, threshold);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_MAG_X) == threshold);
  if (flash_save_required || this->read_register(INC_ALM_MAG_Y) != threshold) {
    write_word(INC_ALM_MAG_Y, threshold);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_MAG_Y) == threshold);
  if (flash_save_required || this->read_register(INC_ALM_MAG_Z) != threshold) {
    write_word(INC_ALM_MAG_Z, threshold);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_ALM_MAG_Z) == threshold);

  // save settings to flash
  if (flash_save_required) {
    this->write(1, INC_GLOB_CMD, _save_to_flash);
    logDebug("ADIS16210 Alarm settings saved to flash");
  }
  ThisThread::sleep_for(100);
}

/* Checks if Alarm x,y,z are trigerred. IT clears diag register
 * @return True if alarm is trigerred
 */
bool TiltSensor::is_alarm_triggered() {
  diag_stat_t reg;
  bool ret = false;

  reg.full = this->read_register(INC_DIAG_STAT);
  // logDebug("diag=0x%x", reg.full);

  if (sample_count <= 1) {
    // on first sample gravity vector has a 1g spike
    ret = false;
    this->write(1, INC_GLOB_CMD, _clear_diag_stat);
  } else if (reg.alarm_x || reg.alarm_y || reg.alarm_z) {
    ret = true;
  }

  return ret;
}

/*  start tilt measurement
 * @return 0 for success. -1 if movement thresholds are exceeded during static
 * measurement
 */
int TiltSensor::start_measurement() {
  LowPowerTimer t;
  int16_t pitch_raw, roll_raw;
  data_ready.enable_irq();

  //##########################
  sample_count = 0;
  this->pitch_stat.reset();
  this->roll_stat.reset();
  t.start();

  while (t.read() < _sample_duration) {
    if (data_rdy_flag) {
      pitch_raw = this->read_register(INC_XINCL_OUT);
      roll_raw = this->read_register(INC_YINCL_OUT);
      this->pitch_stat.update(pitch_raw);
      this->roll_stat.update(roll_raw);
      data_rdy_flag = false;

      // this->update_vdd();
      // logDebug("%d) raw pitch=%d, raw roll=%d, vdd=%f", sample_count,
      // pitch_raw,
      //         roll_raw, vdd);
    }
    if (is_alarm_triggered()) {
      logDebug("moved");
      return -1;
    }

    ThisThread::sleep_for(20);
  }

  t.stop();
  //##########################

  data_ready.disable_irq();
  this->pitch_stat.finalise(&pitch_raw, NULL, NULL);
  this->roll_stat.finalise(&roll_raw, NULL, NULL);
  pitch = pitch_raw * this->INC_SCALE;
  roll = roll_raw * this->INC_SCALE;

  // logDebug("raw pitch=%d, raw roll=%d", pitch_raw, roll_raw);
  logDebug("pitch=%f, roll=%f", pitch, roll);

  this->write(1, INC_GLOB_CMD, _clear_diag_stat);
  return 0;
}

void TiltSensor::update_tilt_isr() {
  data_rdy_flag = true;
  sample_count++;
}

void TiltSensor::update_vdd() {
  uint16_t volt = this->read_register(INC_SUPPLY_OUT);
  this->vdd = volt * this->ADIS_VDD_SCALE;
}