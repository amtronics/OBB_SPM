/*
 * Created Date: Thursday, May 28th 2020, 1:56:34 pm
 * Author: Amin Gholamzadeh
 * -----
 * Last Modified: Thu May 28 2020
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
#ifndef STATISTICS_H
#define STATISTICS_H

#include "mbed.h"

class WelfordOnlineStats {
private:
  uint64_t _count;
  float _mean;
  float _m2;
  int16_t _old_value;

public:
  WelfordOnlineStats() {
    _count = 0;
    _mean = 0;
    _m2 = 0;
    _old_value = 0;
  }

  void reset() {
    _count = 0;
    _mean = 0;
    _m2 = 0;
    _old_value = 0;
  }

  uint64_t get_count() { return _count; }

  /* For a new value newValue, compute the new count, new mean, the new M2.
   * mean accumulates the mean of the entire dataset
   * M2 aggregates the squared distance from the mean
   * count aggregates the number of samples seen so far
   * @param [in] new_value: new data point
   * @return: absolute diff between new and previous data points
   */
  int16_t update(int16_t new_value) {
    _count++;
    float delta = new_value - _mean;
    _mean += delta / _count;
    float delta2 = new_value - _mean;
    _m2 += delta * delta2;

    int16_t dx = abs(new_value - _old_value);
    _old_value = new_value;
    return dx;
  }

  // Retrieve the mean, variance and sample variance from an aggregate
  int finalise(int16_t *mean, int16_t *variance, int16_t *sample_variance) {
    if (_count < 2)
      return -1;

    if (mean)
      *mean = (int16_t)(_mean);
    if (variance)
      *variance = (int16_t)(_m2 / _count);
    if (sample_variance)
      *sample_variance = (int16_t)(_m2 / (_count - 1));
    return 0;
  }
};

#endif // STATISTICS_H
