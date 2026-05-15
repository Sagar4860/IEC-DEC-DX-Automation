// config.h

#ifndef CONFIG_H
#define CONFIG_H

// =============================
// TARGET / COMFORT SETTINGS
// =============================
const float TARGET_TEMP = 22.0;

// =============================
// TIMINGS
// =============================
const unsigned long SENSOR_READ_INTERVAL    = 1000;     // 1 sec
const unsigned long DISPLAY_UPDATE_INTERVAL = 4000;     // 4 sec

const unsigned long FIRST_COMFORT_CHECK     = 180000;   // 15 min
const unsigned long NORMAL_COMFORT_CHECK    = 60000;   // 5 min

// =============================
// LIMITS
// =============================
const float MAX_RH_FOR_DEC = 80.0;

// =============================
// COOLING MODEL CONSTANTS
// =============================
const float EFF_IEC = 0.50;
const float EFF_DEC = 0.80;
const float BF_DX   = 0.40;
const float DX_COIL_TEMP = 12.0;

// =============================
// WATER TANK SETTINGS
// =============================
const float TANK_EMPTY_DISTANCE_CM = 35.0;
const float TANK_FULL_DISTANCE_CM  = 5.0;

#endif