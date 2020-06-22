/*
 * Created Date: Monday, May 18th 2020, 4:59:59 pm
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

#include "configure.h"
#include "config_file.h"
#include "main.h"

#define CONFIGURATION_WAIT_TIME 5 // sec
#define CONFIGURAITON_KEY "zzzz"

void configure_begin() {
  static char rx_param[10];  // 16bit is 5digits
  static char rx_param2[10]; // 16bit is 5digits
  static char rx_param3[10]; // 16bit is 5digits

  char prompt[128];
  int ret = true;

  do {
    strcpy(prompt, "Enter Low Power Accel. Vibration Threshold:");
    getline(prompt, rx_param, sizeof(rx_param));
    ret = flash_config->set_accel_lp_threshold(atoi(rx_param));
  } while (ret);

  do {
    strcpy(prompt, "Enter Low Power Accel. Sampling Frequency:");
    getline(prompt, rx_param, sizeof(rx_param));
    ret = flash_config->set_accel_lp_frequency(atoi(rx_param));
  } while (ret);

  do {
    strcpy(prompt, "Enter Low Pass Filter Cutoff frequency:");
    getline(prompt, rx_param, sizeof(rx_param));
    ret = flash_config->set_accel_low_pass_filter(atoi(rx_param));
  } while (ret);

  do {
    strcpy(prompt, "Enter Accelerometer Sample Rate:");
    getline(prompt, rx_param, sizeof(rx_param));
    ret = flash_config->set_accel_sample_rate(atoi(rx_param));
  } while (ret);

  do {
    strcpy(prompt, "Enter Tilt Measurement Period:");
    getline(prompt, rx_param, sizeof(rx_param));
    ret = flash_config->set_tilt_measurement_period(atoi(rx_param));
  } while (ret);

  for (int i = 0; i < 4; i++) {
    do {
      sprintf(prompt, "Enter Active period %d start time in minutes:", i + 1);
      getline(prompt, rx_param, sizeof(rx_param));

      sprintf(prompt, "Enter Active period %d stop time in minutes:", i + 1);
      getline(prompt, rx_param2, sizeof(rx_param2));

      ret =
          flash_config->set_active_period((atoi(rx_param)), (atoi(rx_param2)));
    } while (ret);
  }

  do {
    strcpy(prompt, "Enter time (Hour):");
    getline(prompt, rx_param, 2);
    strcpy(prompt, "Enter time (Minute):");
    getline(prompt, rx_param2, 2);
    strcpy(prompt, "Enter time (Second):");
    getline(prompt, rx_param3, 2);

    tm time_struct = {.tm_sec = atoi(rx_param3),
               .tm_min = atoi(rx_param2),
               .tm_hour = atoi(rx_param),
               .tm_mday = 1,
               .tm_mon = 0,
               .tm_year = 120};

    time_t secs = mktime(&time_struct);
    ret = ((time_t)-1) == secs;
    set_time(secs);

    secs = time(NULL);
    char buffer[32];
    strftime(buffer, 32, "%H:%M\n", localtime(&secs));
    printf("Time = %s", buffer);
  } while (ret);

  if (flash_config->update_flash())
    logError("couldnt save new config to flash");
}

void configure_check() {
  LowPowerTimer t;
  unsigned short buff_index = 0;
  const char conf_key[] = CONFIGURAITON_KEY;
  char rx_buff[32];
  bool is_activated = false;

  logInfo("Press 'zzzz' to input new configuration");
  t.start();
  while (t.read() < CONFIGURATION_WAIT_TIME && buff_index < sizeof(rx_buff)) {
    if (pc.readable()) {
      rx_buff[buff_index] = pc.getc();
      pc.putc(rx_buff[buff_index]);
      buff_index++;
    }

    // compare the last 4 characters to key to see if they match with key
    if (!strncmp(rx_buff + buff_index - strlen(conf_key), conf_key,
                 strlen(conf_key))) {
      is_activated = true;
      break;
    }

    ThisThread::sleep_for(100);
  }
  t.stop();

  if (is_activated) {
    configure_begin();
    dot->resetCpu();
  }

  return;
}

int getline(char *prompt, char *buff, int size) {
  int sz;

  printf("%s", prompt);
  for (sz = 0; (sz < size) && ((*buff = getchar()) != '\r'); sz++, buff++) {
    putchar(*buff);
    if (*buff == '\\') {
      if (++sz >= size)
        break;
      *buff = getchar();
      putchar(*buff);
      switch (*buff) {
      case 'n':
        *buff = '\n';
        break;
      case 'r':
        *buff = '\r';
        break;
      case 't':
        *buff = '\t';
        break;
      case '\\':
        *buff = '\\';
        break;
      default:
        buff[1] = buff[0];
        buff[0] = '\\';
        buff++;
      }
    } else if (*buff == '\b') {
      // backspace
      if (sz >= 2) {
        buff -= 2;
        sz -= 2;
      }
    }
  };
  putchar('\n');
  *buff = '\0';
  return sz;
}

static char *removeNL(char *str) {
  for (int i = strlen(str) - 1; (str[i] == '\n') || (str[i] == '\r'); i--)
    str[i] = '\0';
  return str;
}