// comfort_manager.h

#ifndef COMFORT_MANAGER_H
#define COMFORT_MANAGER_H

#include "config.h"
#include "system_state.h"

inline bool shouldCheckComfort(unsigned long now) {
  return now >= state.next_comfort_check_time;
}

inline void scheduleFirstComfortCheck(unsigned long now) {
  state.next_comfort_check_time = now + FIRST_COMFORT_CHECK;
  state.first_check_done = false;
}

inline void scheduleNormalComfortCheck(unsigned long now) {
  state.next_comfort_check_time = now + NORMAL_COMFORT_CHECK;
  state.first_check_done = true;
}

#endif