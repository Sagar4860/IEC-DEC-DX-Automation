#ifndef PRESSURE_SENSOR_H
#define PRESSURE_SENSOR_H

#include <Wire.h>
#include <Adafruit_BMP085.h>
#include "data_models.h"

extern Adafruit_BMP085 bmp;


inline void initPressureSensor() {

  if (!bmp.begin()) {

    Serial.println("BMP180 NOT FOUND");
    return;
  }

  Serial.println("BMP180 FOUND");
}

inline void readPressureData(SystemReadings &r) {

  r.pressure = bmp.readPressure();
  r.altitude = bmp.readAltitude();

  r.pressure_valid = true;
}

#endif