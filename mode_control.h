//

#ifndef MODE_CONTROL_H
#define MODE_CONTROL_H

#include <Arduino.h>
#include "pins.h"
#include "system_state.h"

inline void setAllRelaysOff() {
  digitalWrite(RELAY_DEC, LOW);
  digitalWrite(RELAY_IEC, LOW);
  digitalWrite(RELAY_EXHAUST, LOW);
  // digitalWrite(RELAY_DX, LOW);
}

inline void applyMode(Mode mode) {
  setAllRelaysOff();

  switch (mode) {
    case MODE_OFF:
      break;

    case MODE_DEC:
      digitalWrite(RELAY_DEC, HIGH);
      break;

    case MODE_IEC:
      digitalWrite(RELAY_IEC, HIGH);
      digitalWrite(RELAY_EXHAUST, HIGH);
      break;

    case MODE_IDEC:
      digitalWrite(RELAY_IEC, HIGH);
      digitalWrite(RELAY_DEC, HIGH);
      digitalWrite(RELAY_EXHAUST, HIGH);
      break;

    case MODE_IEC_DX:
      digitalWrite(RELAY_IEC, HIGH);
      digitalWrite(RELAY_EXHAUST, HIGH);
      break;

    case MODE_ALL:
      digitalWrite(RELAY_IEC, HIGH);
      digitalWrite(RELAY_DEC, HIGH);
      // digitalWrite(RELAY_DX, HIGH);
      digitalWrite(RELAY_EXHAUST, HIGH);
      break;
  }
}

#endif