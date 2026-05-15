// psychrometrics.h

#ifndef PSYCHROMETRICS_H
#define PSYCHROMETRICS_H

#include <math.h>

const float cp_air = 1.005;
const float h_fg = 2500.0;

// Saturation pressure (kPa)
inline float saturation_pressure(float T) {
  return 0.6108 * exp((17.27 * T) / (T + 237.3));
}

// Humidity ratio (kg/kg)
inline float humidity_ratio(float T, float RH, float P = 101.325) {
  float p_ws = saturation_pressure(T);
  float p_w = (RH / 100.0) * p_ws;
  return 0.622 * p_w / (P - p_w);
}

// Enthalpy (kJ/kg)
inline float enthalpy_air(float T, float w) {
  return cp_air * T + w * (h_fg + 1.88 * T);
}

// RH from humidity ratio
inline float w_to_rh(float T, float w, float P = 101.325) {
  float p_ws = saturation_pressure(T);
  float p_w = (w * P) / (0.622 + w);
  return 100.0 * p_w / p_ws;
}

// Wet bulb approximation
inline float wet_bulb_temp(float T, float RH) {
  return (T * atan(0.151977 * sqrt(RH + 8.313659)) +
          atan(T + RH) -
          atan(RH - 1.676331) +
          0.00391838 * pow(RH, 1.5) * atan(0.023101 * RH) -
          4.686035);
}

#endif