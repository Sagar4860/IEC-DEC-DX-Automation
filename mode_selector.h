// mode_selectors.h

#ifndef MODE_SELECTOR_H
#define MODE_SELECTOR_H

#include "system_state.h"
#include "cooling_models.h"
#include "config.h"

inline bool isComfort(float temp) {
  return temp <= TARGET_TEMP;
}

inline Mode select_mode(float Tin, float RHin, float &predT, float &predRH) {
  float T, RH;

  if (Tin <= TARGET_TEMP) {
    predT = Tin;
    predRH = RHin;
    return MODE_OFF;
  }

  // 1) DEC
  if (RHin < MAX_RH_FOR_DEC) {
    calcDEC(Tin, RHin, T, RH);
    if (isComfort(T)) {
      predT = T; predRH = RH;
      return MODE_DEC;
    }
  }

  // 2) IEC
  calcIEC(Tin, RHin, T, RH);
  if (isComfort(T)) {
    predT = T; predRH = RH;
    return MODE_IEC;
  }

  // 3) IEC + DEC
  calcIDEC(Tin, RHin, T, RH);
  if (isComfort(T)) {
    predT = T; predRH = RH;
    return MODE_IDEC;
  }

  // 4) IEC + DX
  calcIECDX(Tin, RHin, T, RH);
  predT = T; predRH = RH;
  return MODE_IEC_DX;
}

#endif