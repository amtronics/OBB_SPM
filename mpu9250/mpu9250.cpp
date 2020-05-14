/*
 * Created Date: Thursday, May 14th 2020, 2:50:43 pm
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

#include "mpu9250.h"
#include "inv_mpu.h"

InvMpu mpu9250;

int mpu_initialize() {

    mpu9250.testConnection();
    mpu9250.mpu_init();
    mpu9250.mpu_set_sensors(INV_XYZ_ACCEL);
    mpu9250.mpu_configure_fifo(INV_XYZ_ACCEL);
    mpu9250.mpu_set_sample_rate(TRIAL_SAMPLE_RATE);
}


int Sensor::run_calibration() {

  int max_sample_count = 100;
  int effective_sample_count = 0;
  int32_t accelSum[3] = {0}, gyroSum[3] = {0};
  float yprSum[3] = {0};

  setLpMotionInterruptMode(0);
  setFSR(8, 250);
  resetFifo();

  for (int j = 0; j < max_sample_count; j++) {
    if (!updateQuaternions(0)) {
      effective_sample_count++;
      for (int i = 0; i < 3; i++) {
        accelSum[i] += accel[i];
        gyroSum[i] += gyro[i];
      }
      wait_ms(5);
    }
  }

  for (int i = 0; i < 3; i++) {
    accelBias[i] = accelSum[i] / effective_sample_count;
    gyroBias[i] = gyroSum[i] / effective_sample_count;
  }

  effective_sample_count = 0;
  setFSR(2, 2000);
  resetFifo();

  wait_ms(2000);

  for (int j = 0; j < max_sample_count; j++) {
    if (!updateQuaternions(1)) {
      effective_sample_count++;
      for (int i = 0; i < 3; i++)
        yprSum[i] += ypr[i];
      wait_ms(5);
    }
  }

  for (int i = 0; i < 3; i++)
    yprBias[i] = yprSum[i] / effective_sample_count;

  // 1G Due to gravity
  if (accelBias[0] > accelBias[1] && accelBias[0] > accelBias[2])
    accelBias[0] = -4096 + accelBias[0];
  else if (accelBias[1] > accelBias[0] && accelBias[1] > accelBias[2])
    accelBias[1] = -4096 + accelBias[1];
  else if (accelBias[2] > accelBias[0] && accelBias[2] > accelBias[1])
    accelBias[2] = -4096 + accelBias[2];

  extern uint8_t global_motionThreshold; // (mg)  motionThreshold
  extern uint8_t global_lpSampleRate;    // Freq (Hz)

  setLpMotionInterruptMode(1, global_motionThreshold, global_lpSampleRate);

  return 0;
}

int Sensor::run_self_test() {
  int result;
  long gyro_cal[3], accel_cal[3];
  unsigned char i = 0;

  result = dmp.mpu_run_self_test(gyro_cal, accel_cal);
  if (result == 0x7) {
    /* Test passed. We can trust the gyro data here, so let's push it down
     * to the DMP.
     */
    for (i = 0; i < 3; i++) {
      gyro_cal[i] = (long)(gyro_cal[i] * 32.8f); // convert to +-1000dps
      accel_cal[i] *= 4096.f;                    // convert to +-8G
      accel_cal[i] = accel_cal[i] >> 16;
      gyro_cal[i] = (long)(gyro_cal[i] >> 16);
    }
    dmp.mpu_set_gyro_bias_reg(gyro_cal);
    dmp.mpu_set_accel_bias_6500_reg(accel_cal);
    return 0;
  }
  return -1;
}

int Sensor::updateQuaternions(bool yprEnabled) {
  long quat[4];
  short sensors;
  int fail_count = 0;

  while (dmp.dmp_read_fifo(gyro, accel, quat, NULL, &sensors, &fifoCount) !=
         0) {
    fail_count++;
    if (fail_count > 50)
      return -1;
  }

  if (yprEnabled) {
    q.set(quat);
    dmp.dmpGetGravity(&gravity, &q);
    dmp.dmpGetYawPitchRoll(ypr, &q, &gravity);
  } else
    dmp.mpu_get_compass_reg(compass, NULL);

  return 0;
}

int Sensor::getMotionInterrupt() {
  short status[1];
  dmp.mpu_get_int_status(status);
  // printf("int status = 0x%4x, WOM = %i", status[0], status[0] &
  // MPU_INT_STATUS_MOT);

  return (status[0] & MPU_INT_STATUS_MOT);
}

void Sensor::setLpMotionInterruptMode(bool en, unsigned short thresh,
                                      unsigned char lpa_freq) {
  if (en) {
    dmp.mpu_lp_motion_interrupt(thresh, 0, lpa_freq);
  } else {
    dmp.mpu_lp_motion_interrupt(0, 0, 0);
  }
}

/******		Data Getters	**************/

float Sensor::getPitch() { return (ypr[1] - yprBias[1]) * RAD2DEG; }
float Sensor::getRoll() { return (ypr[2] - yprBias[2]) * RAD2DEG; }
float Sensor::getYaw() {
  ypr[0] = wrap_180(ypr[0]);
  return ypr[0] * RAD2DEG;
}

void Sensor::getGyro(short *data) {
  for (int ii = 0; ii < 3; ii++)
    data[ii] = gyro[ii] - gyroBias[ii];
}
void Sensor::getCompass(short *data) {
  for (int ii = 0; ii < 3; ii++)
    data[ii] = compass[ii];
}
void Sensor::getAccel(short *data) {
  for (int ii = 0; ii < 3; ii++)
    data[ii] = accel[ii] - accelBias[ii];
}

/*********************************************/

int Sensor::setFSR(unsigned char accel_fsr, unsigned short gyro_fsr) {
  if (dmp.mpu_set_gyro_fsr(gyro_fsr))
    return -1;
  if (dmp.mpu_set_accel_fsr(accel_fsr))
    return -1;

  return 0;
}
