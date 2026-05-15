//water_levels.h

#ifndef WATER_LEVEL_H
#define WATER_LEVEL_H

#include <Arduino.h>
#include "pins.h"
#include "config.h"
#include "data_models.h"

inline void initWaterLevelSensor() {
  pinMode(ULTRASONIC_TRIG, OUTPUT);
  pinMode(ULTRASONIC_ECHO, INPUT);
  Serial.println("✅ Ultrasonic initialized");
}

inline float readDistanceCM() {
  digitalWrite(ULTRASONIC_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(ULTRASONIC_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG, LOW);

  long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 30000); // timeout 30ms

  if (duration == 0) return -1.0;

  float distance = duration * 0.0343 / 2.0;
  return distance;
}

inline float distanceToPercent(float distance) {
  if (distance < 0) return 0.0;

  if (distance <= TANK_FULL_DISTANCE_CM) return 100.0;
  if (distance >= TANK_EMPTY_DISTANCE_CM) return 0.0;

  float percent = (TANK_EMPTY_DISTANCE_CM - distance) * 100.0 /
                  (TANK_EMPTY_DISTANCE_CM - TANK_FULL_DISTANCE_CM);

  return percent;
}

inline void readWaterData(WaterData &w) {
  float d = readDistanceCM();

  if (d < 0) {
    w.valid = false;
    return;
  }

  w.distance_cm = d;
  w.level_percent = distanceToPercent(d);
  w.valid = true;
}

#endif