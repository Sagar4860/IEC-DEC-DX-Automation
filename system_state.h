// system_state.h

#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

enum Mode {
  MODE_OFF,
  MODE_DEC,
  MODE_IEC,
  MODE_IDEC,
  MODE_IEC_DX,
  MODE_ALL
};

struct SystemState {
  Mode current_mode = MODE_OFF;
  bool first_check_done = false;
  bool comfort_achieved = false;

  unsigned long next_comfort_check_time = 0;
};

extern SystemState state;

#endif