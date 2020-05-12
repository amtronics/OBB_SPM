/*
 * Created Date: Tuesday, May 12th 2020, 3:28:27 pm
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
#ifndef MPU9250_H
#define MPU9250_H

#include "mbed.h"

class MPU9250
{

private:

    // Set initial input parameters
    enum acc_scale_t {
        AFS_2G = 0,
        AFS_4G,
        AFS_8G,
        AFS_16G
    };

    enum gyr_scale_t {
        GFS_250DPS = 0,
        GFS_500DPS,
        GFS_1000DPS,
        GFS_2000DPS
    };

    // Specify sensor full scale
    int Gscale;
    int Ascale;

    //Set up I2C, (SDA,SCL)
    I2C i2c; 

    //Simple read/write to registry addresses
    void write_byte(uint8_t address, uint8_t subAddress, uint8_t data);
    char read_byte(uint8_t address, uint8_t subAddress);
    void read_bytes(uint8_t address, uint8_t subAddress, uint8_t count, uint8_t * dest);

public:

    //Constructor
    MPU9250();

    //get scale
    int get_gyr_scale();
    int get_acc_scale();


    //Sampling Frequency
    uint16_t get_frequency();
    
    //Checks data ready interrupt
    bool data_ready();

    //read data
    void get_accel(int16_t * destination);
    void get_gyro(int16_t * destination);
    int16_t get_temp();


    // Configure the motion detection control for low power accelerometer mode
    void set_lp_mode();
    void reset();
    void initialise();
    void poweroff_magnetometer ();

    // Accelerometer and gyroscope self test; check calibration wrt factory settings
    void self_test(float * destination); // Should return percent deviation from factory trim values, +/- 14 or less deviation is a pass

};





#endif // MPU9250_H
