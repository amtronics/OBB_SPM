/*
 * Created Date: Wednesday, May 20th 2020, 1:13:06 pm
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
#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "mbed.h"

class FileSystem {
private:
  typedef union {
    uint8_t _byteArray[8];

    struct {
      int16_t _first_word; //used for reading

      int16_t param1;
      int16_t param2;
      int16_t param3;

      int16_t _last_word;//used for reading
    };
  } flash_config_t;

  const char *filename = "system.conf";
  const int16_t FIRST_LAST_WORD = 0x55;
  int config_exist ();
  

public:
  int write_config(flash_config_t config);
  flash_config_t read_config();
};

#endif // FILESYSTEM_H
