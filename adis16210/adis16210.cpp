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

  spi.format(16, 3);
  spi.frequency(1000000);
  _sample_duration = sample_duration;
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
  logTrace("spi rx data %d", rx_data);

  return (rx_data); // dummy write
}

void TiltSensor::turn_off() {
  vdd1.input();
  vdd2.input();
}

void TiltSensor::turn_on() {
  vdd1.output();
  vdd2.output();

  vdd1 = vdd2 = 1;
  ThisThread::sleep_for(200); // 156ms quoted on datasheet
}

int TiltSensor::test_connection() {
  uint16_t prod_id = this->read_register(INC_PROD_ID);
  logDebug("Tilt sensor Product-Id: %d", prod_id);
  return (INC_ID == prod_id);
}

void TiltSensor::begin() {
  MBED_ASSERT(test_connection());
  int flash_save_required = false;

  // software reset
  this->write(1, INC_GLOB_CMD, 0x80);
  ThisThread::sleep_for(100);

  // self test
  this->write(1, INC_GLOB_CMD, 0x04);
  ThisThread::sleep_for(100);

  // flash memory test
  this->write(1, INC_GLOB_CMD, 0x10);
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
  if (flash_save_required || this->read_register(INC_MSC_CTRL) != 0x0202) {
    this->write(1, INC_MSC_CTRL, 0x02);
    this->write(1, INC_MSC_CTRL + 1, 0x02);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_MSC_CTRL) == 0x0202);

  // digital filtering
  // AVG_CNT value m=9 n=512 averages fs=1Hz (table 23)
  if (flash_save_required || this->read_register(INC_AVG_CNT) != 0x09) {
    this->write(1, INC_AVG_CNT, 0x09);
    flash_save_required = true;
  }
  MBED_ASSERT(this->read_register(INC_AVG_CNT) == 0x09);

  // save settings to flash
  if (flash_save_required) {
    this->write(1, INC_GLOB_CMD, 0x40);
    logDebug("ADIS16210 configuration saved to flash");
  }
  ThisThread::sleep_for(100);

  uint16_t temp = this->read_register(INC_DIAG_STAT);
  if (temp) {
    logError("tilt sensor DIAG_STAT= 0x%x", temp);
  }
  MBED_ASSERT(!temp);
}

void TiltSensor::update_tilt() {
  // data_ready is active low

  while (data_ready)
    ;
  this->_pitch = this->read_register(INC_XINCL_OUT);

  while (data_ready)
    ;
  this->_roll = this->read_register(INC_YINCL_OUT);

  pitch = _pitch * this->INC_SCALE;
  roll = _roll * this->INC_SCALE;
}
