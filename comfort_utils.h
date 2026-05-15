//confort_utils.h

#ifndef COMFORT_UTILS_H
#define COMFORT_UTILS_H

#include "system_state.h"
#include "data_models.h"
#include "config.h"

inline float getFinalSupplyTemp(const SystemReadings &r, Mode mode) {
  switch (mode) {
    case MODE_DEC:
      return r.after_dec.temperature;

    case MODE_IEC:
      return r.after_iec.temperature;

    case MODE_IDEC:
      return r.after_dec.temperature;

    case MODE_IEC_DX:
      return r.after_dx.temperature;

    case MODE_ALL:
      return r.after_dx.temperature;

    case MODE_OFF:
    default:
      return r.ambient.temperature;
  }
}

inline bool isComfortAchievedByMode(const SystemReadings &r, Mode mode) {
  float finalTemp = getFinalSupplyTemp(r, mode);
  return finalTemp <= TARGET_TEMP;
}

#endif