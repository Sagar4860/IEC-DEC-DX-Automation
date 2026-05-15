// cooling_models.h
#ifndef COOLING_MODELS_H
#define COOLING_MODELS_H

#include "psychrometrics.h"
#include "config.h"

inline void calcDEC(float Tin, float RHin, float &Tout, float &RHout) {
  float Twb = wet_bulb_temp(Tin, RHin);

  Tout = Tin - EFF_DEC * (Tin - Twb);

  float w_in = humidity_ratio(Tin, RHin);
  float w_sat_twb = humidity_ratio(Twb, 100.0);

  float w_out = w_in + EFF_DEC * (w_sat_twb - w_in);

  RHout = w_to_rh(Tout, w_out);

  if (RHout > 100.0) RHout = 100.0;
  if (RHout < 0.0) RHout = 0.0;
}

inline void calcIEC(float Tin, float RHin, float &Tout, float &RHout) {
  // Step 1: inlet humidity ratio
  float w_in = humidity_ratio(Tin, RHin);

  // Step 2: wet bulb temperature
  float Twb = wet_bulb_temp(Tin, RHin);

  // Step 3: outlet temperature (effectiveness model)
  Tout = Tin - EFF_IEC * (Tin - Twb);

  // Step 4: humidity ratio remains constant
  float w_out = w_in;

  // Step 5: compute RH at new temperature
  RHout = w_to_rh(Tout, w_out);

  // Step 6: clamp (safety)
  if (RHout > 100.0) RHout = 100.0;
  if (RHout < 0.0) RHout = 0.0;
}

inline void calcIDEC(float Tin, float RHin, float &Tout, float &RHout) {
  float T1, RH1;
  calcIEC(Tin, RHin, T1, RH1);
  calcDEC(T1, RH1, Tout, RHout);
}

inline void calcDX(float Tin, float RHin, float &Tout, float &RHout) {
  float w_in = humidity_ratio(Tin, RHin);
  float w_coil = humidity_ratio(DX_COIL_TEMP, 100);

  Tout = BF_DX * Tin + (1 - BF_DX) * DX_COIL_TEMP;
  float w_out = BF_DX * w_in + (1 - BF_DX) * w_coil;

  float w_sat = humidity_ratio(Tout, 100);
  if (w_out > w_sat) w_out = w_sat;

  RHout = w_to_rh(Tout, w_out);
}

inline void calcIECDX(float Tin, float RHin, float &Tout, float &RHout) {
  float T1, RH1;
  calcIEC(Tin, RHin, T1, RH1);
  calcDX(T1, RH1, Tout, RHout);
}

#endif