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
#include "dot_util.h"

#define CONFIGURATION_WAIT_TIME 5 // sec
#define CONFIGURAITON_KEY "ZZZZ"

void configure_begin() {
  static char low_power_accel_threshold[10];
  static char low_power_accel_frequency[10];

  char prompt[128];

  strcpy(prompt, "Enter Low Power Accel. Vibration Threshold:");
  getline(prompt, low_power_accel_threshold, sizeof(port_s));
  atoi(low_power_accel_threshold);

  strcpy(prompt, "Enter Low Power Accel. Sampling Frequency:");
  getline(prompt, low_power_accel_frequency, sizeof(port_s));
  atoi(low_power_accel_frequency);

  //@TODO: Rest of them...
  // implement sanity check
  // atol for long
}

void configure_check() {
  LowPowerTimer t;
  unsigned short buff_index = 0;
  const char conf_key[] = CONFIGURAITON_KEY;
  char rx_buff[32];
  bool is_activated = false;

  t.start();
  while (t.read() < CONFIGURATION_WAIT_TIME) {
    if (pc.readable()) {
      rx_buff[buff_index] = pc.getc();
    }

    // compare the last "strlen(conf_key)" characters to key to see if they
    // match
    if (!strncmp(rx_buff + strlen(conf_key), conf_key, strlen(conf_key))) {
      is_activated = true;
      break;
    }

    ThisThread::sleep_for(100);
  }
  t.stop();

  if (is_activated) {
    configure_begin();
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