// mode+utils
#ifndef MODE_UTILS_H
#define MODE_UTILS_H

#include "system_state.h"

inline const char* modeToString(Mode mode) {
  switch (mode) {
    case MODE_OFF:    return "OFF";
    case MODE_DEC:    return "DEC";
    case MODE_IEC:    return "IEC";
    case MODE_IDEC:   return "IEC_DEC";
    case MODE_IEC_DX: return "IEC_DX";
    case MODE_ALL:    return "ALL";
    default:          return "UNKNOWN";
  }
}

#endif