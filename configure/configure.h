/*
 * Created Date: Tuesday, May 12th 2020, 2:44:35 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Mon May 18 2020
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
#ifndef CONFIGURE_H
#define CONFIGURE_H

void configure_check();
int getline(char *prompt, char *buff, int size);
void configure_begin();
int configure_set_time(char hour, char minute, char second);

#endif // CONFIGURE_H
