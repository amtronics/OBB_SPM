/*
 * Created Date: Tuesday, May 12th 2020, 3:28:15 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Tue May 12 2020
 * Modified By: Amin Gholamzadeh
 * -----
 * Copyright (c) 2020 Omnicom Balfour Beatty
 * 
 * Balfour Beatty 2020 - All rights reserved
 * -----
 * HISTORY:
 * Date      	By	Comments
 * ----------	---	----------------------------------------------------------
 */


#include "mpu9250.h"

#define MPU6050_RA_XGOFFS_TC        0x00 // Bit 7 PWR_MODE, bits 6:1 XG_OFFS_TC, bit 0 OTP_BNK_VLD                 
#define MPU6050_RA_YGOFFS_TC        0x01
#define MPU6050_RA_ZGOFFS_TC        0x02
#define MPU6050_RA_X_FINE_GAIN      0x03 // [7:0] fine gain
#define MPU6050_RA_Y_FINE_GAIN      0x04
#define MPU6050_RA_Z_FINE_GAIN      0x05
#define MPU6050_RA_XA_OFFSET_H      0x06 // User-defined trim values for accelerometer
#define MPU6050_RA_XA_OFFSET_L_TC   0x07
#define MPU6050_RA_YA_OFFSET_H      0x08
#define MPU6050_RA_YA_OFFSET_L_TC   0x09
#define MPU6050_RA_ZA_OFFSET_H      0x0A
#define MPU6050_RA_ZA_OFFSET_L_TC   0x0B
#define MPU6050_RA_SELF_TEST_X      0x0D
#define MPU6050_RA_SELF_TEST_Y      0x0E
#define MPU6050_RA_SELF_TEST_Z      0x0F
#define MPU6050_RA_SELF_TEST_A      0x10
#define MPU6050_RA_XG_OFFS_USRH     0x13  // User-defined trim values for gyroscope; supported in MPU-6050?
#define MPU6050_RA_XG_OFFS_USRL     0x14
#define MPU6050_RA_YG_OFFS_USRH     0x15
#define MPU6050_RA_YG_OFFS_USRL     0x16
#define MPU6050_RA_ZG_OFFS_USRH     0x17
#define MPU6050_RA_ZG_OFFS_USRL     0x18
#define MPU6050_RA_SMPLRT_DIV       0x19
#define MPU6050_RA_CONFIG           0x1A
#define MPU6050_RA_GYRO_CONFIG      0x1B
#define MPU6050_RA_ACCEL_CONFIG     0x1C
#define MPU6050_RA_FF_THR           0x1D  // Free-fall
#define MPU6050_RA_FF_DUR           0x1E  // Free-fall
#define MPU6050_RA_MOT_THR          0x1F  // Motion detection threshold bits [7:0]
#define MPU6050_RA_MOT_DUR          0x20  // Duration counter threshold for motion interrupt generation, 1 kHz rate, LSB = 1 ms
#define MPU6050_RA_ZMOT_THR         0x21  // Zero-motion detection threshold bits [7:0]
#define MPU6050_RA_ZRMOT_DUR        0x22  // Duration counter threshold for zero motion interrupt generation, 16 Hz rate, LSB = 64 ms
#define MPU6050_RA_FIFO_EN          0x23
#define MPU6050_RA_I2C_MST_CTRL     0x24
#define MPU6050_RA_I2C_SLV0_ADDR    0x25
#define MPU6050_RA_I2C_SLV0_REG     0x26
#define MPU6050_RA_I2C_SLV0_CTRL    0x27
#define MPU6050_RA_I2C_SLV1_ADDR    0x28
#define MPU6050_RA_I2C_SLV1_REG     0x29
#define MPU6050_RA_I2C_SLV1_CTRL    0x2A
#define MPU6050_RA_I2C_SLV2_ADDR    0x2B
#define MPU6050_RA_I2C_SLV2_REG     0x2C
#define MPU6050_RA_I2C_SLV2_CTRL    0x2D
#define MPU6050_RA_I2C_SLV3_ADDR    0x2E
#define MPU6050_RA_I2C_SLV3_REG     0x2F
#define MPU6050_RA_I2C_SLV3_CTRL    0x30
#define MPU6050_RA_I2C_SLV4_ADDR    0x31
#define MPU6050_RA_I2C_SLV4_REG     0x32
#define MPU6050_RA_I2C_SLV4_DO      0x33
#define MPU6050_RA_I2C_SLV4_CTRL    0x34
#define MPU6050_RA_I2C_SLV4_DI      0x35
#define MPU6050_RA_I2C_MST_STATUS   0x36
#define MPU6050_RA_INT_PIN_CFG      0x37
#define MPU6050_RA_INT_ENABLE       0x38
#define MPU6050_RA_INT_STATUS       0x3A
#define MPU6050_RA_ACCEL_XOUT_H     0x3B
#define MPU6050_RA_ACCEL_XOUT_L     0x3C
#define MPU6050_RA_ACCEL_YOUT_H     0x3D
#define MPU6050_RA_ACCEL_YOUT_L     0x3E
#define MPU6050_RA_ACCEL_ZOUT_H     0x3F
#define MPU6050_RA_ACCEL_ZOUT_L     0x40
#define MPU6050_RA_TEMP_OUT_H       0x41
#define MPU6050_RA_TEMP_OUT_L       0x42
#define MPU6050_RA_GYRO_XOUT_H      0x43
#define MPU6050_RA_GYRO_XOUT_L      0x44
#define MPU6050_RA_GYRO_YOUT_H      0x45
#define MPU6050_RA_GYRO_YOUT_L      0x46
#define MPU6050_RA_GYRO_ZOUT_H      0x47
#define MPU6050_RA_GYRO_ZOUT_L      0x48
#define MPU6050_RA_EXT_SENS_DATA_00 0x49
#define MPU6050_RA_EXT_SENS_DATA_01 0x4A
#define MPU6050_RA_EXT_SENS_DATA_02 0x4B
#define MPU6050_RA_EXT_SENS_DATA_03 0x4C
#define MPU6050_RA_EXT_SENS_DATA_04 0x4D
#define MPU6050_RA_EXT_SENS_DATA_05 0x4E
#define MPU6050_RA_EXT_SENS_DATA_06 0x4F
#define MPU6050_RA_EXT_SENS_DATA_07 0x50
#define MPU6050_RA_EXT_SENS_DATA_08 0x51
#define MPU6050_RA_EXT_SENS_DATA_09 0x52
#define MPU6050_RA_EXT_SENS_DATA_10 0x53
#define MPU6050_RA_EXT_SENS_DATA_11 0x54
#define MPU6050_RA_EXT_SENS_DATA_12 0x55
#define MPU6050_RA_EXT_SENS_DATA_13 0x56
#define MPU6050_RA_EXT_SENS_DATA_14 0x57
#define MPU6050_RA_EXT_SENS_DATA_15 0x58
#define MPU6050_RA_EXT_SENS_DATA_16 0x59
#define MPU6050_RA_EXT_SENS_DATA_17 0x5A
#define MPU6050_RA_EXT_SENS_DATA_18 0x5B
#define MPU6050_RA_EXT_SENS_DATA_19 0x5C
#define MPU6050_RA_EXT_SENS_DATA_20 0x5D
#define MPU6050_RA_EXT_SENS_DATA_21 0x5E
#define MPU6050_RA_EXT_SENS_DATA_22 0x5F
#define MPU6050_RA_EXT_SENS_DATA_23 0x60
#define MPU6050_RA_I2C_SLV0_DO      0x63
#define MPU6050_RA_I2C_SLV1_DO      0x64
#define MPU6050_RA_I2C_SLV2_DO      0x65
#define MPU6050_RA_I2C_SLV3_DO      0x66
#define MPU6050_RA_USER_CTRL        0x6A  // Bit 7 enable DMP, bit 3 reset DMP
#define MPU6050_RA_PWR_MGMT_1       0x6B // Device defaults to the SLEEP mode
#define MPU6050_RA_PWR_MGMT_2       0x6C
#define MPU6050_RA_DMP_BANK         0x6D  // Activates a specific bank in the DMP
#define MPU6050_RA_DMP_RW_PNT       0x6E  // Set read/write pointer to a specific start address in specified DMP bank
#define MPU6050_RA_DMP_REG          0x6F  // Register in DMP from which to read or to which to write
#define MPU6050_RA_DMP_REG_1        0x70
#define MPU6050_RA_DMP_REG_2        0x71
#define MPU6050_RA_FIFO_COUNTH      0x72
#define MPU6050_RA_FIFO_COUNTL      0x73
#define MPU6050_RA_FIFO_R_W         0x74
#define MPU6050_RA_WHO_AM_I         0x75 // Should return 0x68

// Using the GY-521 breakout board, I set ADO to 0 by grounding through a 4k7 resistor
// Seven-bit device address is 110100 for ADO = 0 and 110101 for ADO = 1

//#define MPU6050_ADDRESS 0x69<<1  // Device address when ADO = 1
#define MPU6050_ADDRESS 0x68<<1  // Device address when ADO = 0


//Magnetometer Registers
#define AK8963_ADDRESS   0x0C<<1
#define AK8963_WHO_AM_I  0x00 // should return 0x48
#define AK8963_INFO      0x01
#define AK8963_ST2       0x09  // Data overflow bit 3 and data read error status bit 2
#define AK8963_CNTL      0x0A  // Power down (0000), single-measurement (0001), self-test (1000) and Fuse ROM (1111) modes on bits 3:0


MPU9250::MPU9250():i2c(I2C_SDA, I2C_SCL)
{
    Gscale = GFS_250DPS;
    Ascale = AFS_16G;
    //memset(gyroBias, 0, sizeof(gyroBias));
    // memset(accelBias, 0, sizeof(accelBias));

    i2c.frequency(400000);  // use fast (400 kHz) I2C
}

void MPU9250::write_byte(uint8_t address, uint8_t subAddress, uint8_t data)
{
    char data_write[2];
    data_write[0] = subAddress;
    data_write[1] = data;
    i2c.write(address, data_write, 2, 0);
}

char MPU9250::read_byte(uint8_t address, uint8_t subAddress)
{
    char data[1]; // `data` will store the register data
    char data_write[1];
    data_write[0] = subAddress;
    i2c.write(address, data_write, 1, 1); // no stop
    i2c.read(address, data, 1, 0);
    return data[0];
}

void MPU9250::read_bytes(uint8_t address, uint8_t subAddress, uint8_t count, uint8_t * dest)
{
    char data[14];
    char data_write[1];
    data_write[0] = subAddress;
    i2c.write(address, data_write, 1, 1); // no stop
    i2c.read(address, data, count, 0);
    for(int ii = 0; ii < count; ii++) {
        dest[ii] = data[ii];
    }
}


int MPU9250::get_gyr_scale()
{
    int scale;
    switch (Gscale) {
            // Possible gyro scales (and their register bit settings) are:
            // 250 DPS (00), 500 DPS (01), 1000 DPS (10), and 2000 DPS  (11).
            // Here's a bit of an algorith to calculate DPS/(ADC tick) based on that 2-bit value:
        case GFS_250DPS:
            scale = 250;
        case GFS_500DPS:
            scale = 500;
        case GFS_1000DPS:
            scale = 1000;
        case GFS_2000DPS:
            scale = 2000;
    }
    return scale;
}

int MPU9250::get_acc_scale()
{
    int scale;
    switch (Ascale) {
            // Possible accelerometer scales (and their register bit settings) are:
            // 2 Gs (00), 4 Gs (01), 8 Gs (10), and 16 Gs  (11).
            // Here's a bit of an algorith to calculate DPS/(ADC tick) based on that 2-bit value:
        case AFS_2G:
            scale = 2;
        case AFS_4G:
            scale = 4;
        case AFS_8G:
            scale = 8;
        case AFS_16G:
            scale = 16;
    }
    return scale;

}

uint16_t MPU9250::get_frequency()
{
  return (uint16_t)(1000/ (1 + read_byte(MPU6050_ADDRESS, MPU6050_RA_SMPLRT_DIV)) );  // Use a 100 Hz rate; the same rate set in MPU6050_RA_CONFIG above
}

void MPU9250::get_accel(int16_t * destination)
{
    uint8_t rawData[6];  // x/y/z accel register data stored here
    read_bytes(MPU6050_ADDRESS, MPU6050_RA_ACCEL_XOUT_H, 6, &rawData[0]);  // Read the six raw data registers into data array


    destination[0] = (int16_t)(((int16_t)rawData[0] << 8) | rawData[1]) ;  // Turn the MSB and LSB into a signed 16-bit value
    destination[1] = (int16_t)(((int16_t)rawData[2] << 8) | rawData[3]) ;
    destination[2] = (int16_t)(((int16_t)rawData[4] << 8) | rawData[5]) ;

}

void MPU9250::get_gyro(int16_t * destination)
{
    uint8_t rawData[6];  // x/y/z gyro register data stored here
    read_bytes(MPU6050_ADDRESS, MPU6050_RA_GYRO_XOUT_H, 6, &rawData[0]);  // Read the six raw data registers sequentially into data array

    destination[0] = (int16_t)(((int16_t)rawData[0] << 8) | rawData[1]) ;  // Turn the MSB and LSB into a signed 16-bit value
    destination[1] = (int16_t)(((int16_t)rawData[2] << 8) | rawData[3]) ;
    destination[2] = (int16_t)(((int16_t)rawData[4] << 8) | rawData[5]) ;

}

int16_t MPU9250::get_temp()
{
    uint8_t rawData[2];  // x/y/z gyro register data stored here
    read_bytes(MPU6050_ADDRESS, MPU6050_RA_TEMP_OUT_H, 2, &rawData[0]);  // Read the two raw data registers sequentially into data array
    return (int16_t)(((int16_t)rawData[0]) << 8 | rawData[1]) ;  // Turn the MSB and LSB into a 16-bit value
}

bool MPU9250::data_ready()
{
    return read_byte(MPU6050_ADDRESS, MPU6050_RA_INT_STATUS) & 0x01;
}



// Configure the motion detection control for low power accelerometer mode
void MPU9250::set_lp_mode()
{

// The sensor has a high-pass filter necessary to invoke to allow the sensor motion detection algorithms work properly
// Motion detection occurs on free-fall (acceleration below a threshold for some time for all axes), motion (acceleration
// above a threshold for some time on at least one axis), and zero-motion toggle (acceleration on each axis less than a
// threshold for some time sets this flag, motion above the threshold turns it off). The high-pass filter takes gravity out
// consideration for these threshold evaluations; otherwise, the flags would be set all the time!

    uint8_t c = read_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, c & ~0x30); // Clear sleep and cycle bits [5:6]
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, c |  0x30); // Set sleep and cycle bits [5:6] to zero to make sure accelerometer is running

    c = read_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2, c & ~0x38); // Clear standby XA, YA, and ZA bits [3:5]
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2, c |  0x00); // Set XA, YA, and ZA bits [3:5] to zero to make sure accelerometer is running

    c = read_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG);
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c & ~0x07); // Clear high-pass filter bits [2:0]
// Set high-pass filter to 0) reset (disable), 1) 5 Hz, 2) 2.5 Hz, 3) 1.25 Hz, 4) 0.63 Hz, or 7) Hold
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG,  c | 0x00);  // Set MPU6050_RA_ACCEL_HPF to 0; reset mode disbaling high-pass filter

    c = read_byte(MPU6050_ADDRESS, MPU6050_RA_CONFIG);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_CONFIG, c & ~0x07); // Clear low-pass filter bits [2:0]
    write_byte(MPU6050_ADDRESS, MPU6050_RA_CONFIG, c |  0x00);  // Set DLPD_CFG to 0; 260 Hz bandwidth, 1 kHz rate

    c = read_byte(MPU6050_ADDRESS, MPU6050_RA_INT_ENABLE);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_INT_ENABLE, c & ~0xFF);  // Clear all interrupts
    write_byte(MPU6050_ADDRESS, MPU6050_RA_INT_ENABLE, 0x40);  // Enable motion threshold (bits 5) interrupt only

// Motion detection interrupt requires the absolute value of any axis to lie above the detection threshold
// for at least the counter duration
    write_byte(MPU6050_ADDRESS, MPU6050_RA_MOT_THR, 0x80); // Set motion detection to 0.256 g; LSB = 2 mg
    write_byte(MPU6050_ADDRESS, MPU6050_RA_MOT_DUR, 0x01); // Set motion detect duration to 1  ms; LSB is 1 ms @ 1 kHz rate

    ThisThread::sleep_for(100);  // Add delay for accumulation of samples

    c = read_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG);
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c & ~0x07); // Clear high-pass filter bits [2:0]
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c |  0x07);  // Set MPU6050_RA_ACCEL_HPF to 7; hold the initial accleration value as a referance

    c = read_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2, c & ~0xC7); // Clear standby XA, YA, and ZA bits [3:5] and LP_WAKE_CTRL bits [6:7]
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_2, c |  0x47); // Set wakeup frequency to 5 Hz, and disable XG, YG, and ZG gyros (bits [0:2])

    c = read_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, c & ~0x20); // Clear sleep and cycle bit 5
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, c |  0x20); // Set cycle bit 5 to begin low power accelerometer motion interrupts

}


void MPU9250::reset()
{
    // reset device
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, 0x80); // Write a one to bit 7 reset bit; toggle reset device
    ThisThread::sleep_for(100);
}


void MPU9250::initialise()
{
// Initialize MPU6050 device
// wake up device
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, 0x00); // Clear sleep mode bit (6), enable all sensors
    ThisThread::sleep_for(100); // Delay 100 ms for PLL to get established on x-axis gyro; should check for PLL ready interrupt

// get stable time source
    write_byte(MPU6050_ADDRESS, MPU6050_RA_PWR_MGMT_1, 0x01);  // Set clock source to be PLL with x-axis gyroscope reference, bits 2:0 = 001

// Configure Gyro and Accelerometer
// Disable FSYNC and set accelerometer and gyro bandwidth to 21 and 20 Hz, respectively;
// DLPF_CFG = bits 2:0 = 100; this sets the sample rate at 1 kHz for both
// Maximum delay is 8.5 ms which is just over a 100 Hz maximum rate
    write_byte(MPU6050_ADDRESS, MPU6050_RA_CONFIG, 0x04);

// Set sample rate = gyroscope output rate/(1 + MPU6050_RA_SMPLRT_DIV)
    write_byte(MPU6050_ADDRESS, MPU6050_RA_SMPLRT_DIV, 0x09);  // Use a 100 Hz rate; the same rate set in MPU6050_RA_CONFIG above

// Set gyroscope full scale range
// Range selects FS_SEL and AFS_SEL are 0 - 3, so 2-bit values are left-shifted into positions 4:3
    uint8_t c =  read_byte(MPU6050_ADDRESS,  MPU6050_RA_GYRO_CONFIG);
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_GYRO_CONFIG, c & ~0xE0); // Clear self-test bits [7:5]
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_GYRO_CONFIG, c & ~0x18); // Clear AFS bits [4:3]
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_GYRO_CONFIG, c | Gscale << 3); // Set full scale range for the gyro

// Set accelerometer configuration
    c =  read_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG);
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c & ~0xE0); // Clear self-test bits [7:5]
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c & ~0x18); // Clear AFS bits [4:3]
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, c | Ascale << 3); // Set full scale range for the accelerometer

    // Configure Interrupts and Bypass Enable
    // Set interrupt pin active high, push-pull, and clear on read of MPU6050_RA_INT_STATUS, enable I2C_BYPASS_EN so additional chips
    // can join the I2C bus and all can be controlled by the Arduino as master
    write_byte(MPU6050_ADDRESS, MPU6050_RA_INT_PIN_CFG, 0x22);
    write_byte(MPU6050_ADDRESS, MPU6050_RA_INT_ENABLE, 0x01);  // Enable data ready (bit 0) interrupt
}


// Accelerometer and gyroscope self test; check calibration wrt factory settings
void MPU9250::self_test(float * destination) // Should return percent deviation from factory trim values, +/- 14 or less deviation is a pass
{
    uint8_t rawData[4] = {0, 0, 0, 0};
    uint8_t selfTest[6];
    float factoryTrim[6];

    // Configure the accelerometer for self-test
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_ACCEL_CONFIG, 0xF0); // Enable self test on all three axes and set accelerometer range to +/- 8 g
    write_byte(MPU6050_ADDRESS,  MPU6050_RA_GYRO_CONFIG,  0xE0); // Enable self test on all three axes and set gyro range to +/- 250 degrees/s
    ThisThread::sleep_for(250); // Delay a while to let the device execute the self-test
    rawData[0] = read_byte(MPU6050_ADDRESS,   MPU6050_RA_SELF_TEST_X); // X-axis self-test results
    rawData[1] = read_byte(MPU6050_ADDRESS,   MPU6050_RA_SELF_TEST_Y); // Y-axis self-test results
    rawData[2] = read_byte(MPU6050_ADDRESS,   MPU6050_RA_SELF_TEST_Z); // Z-axis self-test results
    rawData[3] = read_byte(MPU6050_ADDRESS,   MPU6050_RA_SELF_TEST_A); // Mixed-axis self-test results
    // Extract the acceleration test results first
    selfTest[0] = (rawData[0] >> 3) | (rawData[3] & 0x30) >> 4 ; // XA_TEST result is a five-bit unsigned integer
    selfTest[1] = (rawData[1] >> 3) | (rawData[3] & 0x0C) >> 4 ; // YA_TEST result is a five-bit unsigned integer
    selfTest[2] = (rawData[2] >> 3) | (rawData[3] & 0x03) >> 4 ; // ZA_TEST result is a five-bit unsigned integer
    // Extract the gyration test results first
    selfTest[3] = rawData[0]  & 0x1F ; // XG_TEST result is a five-bit unsigned integer
    selfTest[4] = rawData[1]  & 0x1F ; // YG_TEST result is a five-bit unsigned integer
    selfTest[5] = rawData[2]  & 0x1F ; // ZG_TEST result is a five-bit unsigned integer
    // Process results to allow final comparison with factory set values
    factoryTrim[0] = (4096.0f*0.34f)*(pow( (0.92f/0.34f) , ((selfTest[0] - 1.0f)/30.0f))); // FT[Xa] factory trim calculation
    factoryTrim[1] = (4096.0f*0.34f)*(pow( (0.92f/0.34f) , ((selfTest[1] - 1.0f)/30.0f))); // FT[Ya] factory trim calculation
    factoryTrim[2] = (4096.0f*0.34f)*(pow( (0.92f/0.34f) , ((selfTest[2] - 1.0f)/30.0f))); // FT[Za] factory trim calculation
    factoryTrim[3] =  ( 25.0f*131.0f)*(pow( 1.046f , (selfTest[3] - 1.0f) ));             // FT[Xg] factory trim calculation
    factoryTrim[4] =  (-25.0f*131.0f)*(pow( 1.046f , (selfTest[4] - 1.0f) ));             // FT[Yg] factory trim calculation
    factoryTrim[5] =  ( 25.0f*131.0f)*(pow( 1.046f , (selfTest[5] - 1.0f) ));             // FT[Zg] factory trim calculation

//  Output self-test results and factory trim calculation if desired
//  Serial.println(selfTest[0]); Serial.println(selfTest[1]); Serial.println(selfTest[2]);
//  Serial.println(selfTest[3]); Serial.println(selfTest[4]); Serial.println(selfTest[5]);
//  Serial.println(factoryTrim[0]); Serial.println(factoryTrim[1]); Serial.println(factoryTrim[2]);
//  Serial.println(factoryTrim[3]); Serial.println(factoryTrim[4]); Serial.println(factoryTrim[5]);

// Report results as a ratio of (STR - FT)/FT; the change from Factory Trim of the Self-Test Response
// To get to percent, must multiply by 100 and subtract result from 100
    for (int i = 0; i < 6; i++) {
        destination[i] = 100.0f + 100.0f*(selfTest[i] - factoryTrim[i])/factoryTrim[i]; // Report percent differences
    }

}

void MPU9250::poweroff_magnetometer (){
    
}



