// multiplexer.h 

#ifndef MULTIPLEXER_H
#define MULTIPLEXER_H

#include <Wire.h>
#include "pins.h"

inline void tcaSelect(uint8_t i) {
  if (i > 7) return;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();
}

inline void tcaDisable() {
  Wire.beginTransmission(TCAADDR);
  Wire.write(0);
  Wire.endTransmission();
}

#endif