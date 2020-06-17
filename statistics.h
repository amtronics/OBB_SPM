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
public:
  WelfordOnlineStats() : m_n(0) {}

  void reset() { m_n = 0; }

  int16_t update(int16_t x) {
    m_n++;

    // See Knuth TAOCP vol 2, 3rd edition, page 232
    if (m_n == 1) {
      m_oldM = m_newM = x;
      m_oldS = 0.0;
      old_x = 0;
    } else {
      m_newM = m_oldM + (x - m_oldM) / m_n;
      m_newS = m_oldS + (x - m_oldM) * (x - m_newM);

      // set up for next iteration
      m_oldM = m_newM;
      m_oldS = m_newS;
    }

    int16_t dx = abs(x - old_x);
    old_x = x;
    return dx;
  }

  int NumDataValues() const { return m_n; }

  double Mean() const { return (m_n > 0) ? m_newM : 0.0; }

  double Variance() const { return ((m_n > 1) ? m_newS / (m_n - 1) : 0.0); }

  double StandardDeviation() const { return sqrt(Variance()); }

private:
  int m_n;
  double m_oldM, m_newM, m_oldS, m_newS;
  int16_t old_x;
};

#endif // STATISTICS_H
