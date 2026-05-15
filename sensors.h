// sensor.h
#ifndef SENSORS_H
#define SENSORS_H

#include <Adafruit_SHT4x.h>
#include "multiplexer.h"
#include "data_models.h"

Adafruit_SHT4x sht4 = Adafruit_SHT4x();

inline void initSensors() {
  tcaSelect(7); // initialize any one channel first
  if (!sht4.begin()) {
    Serial.println("⚠️ SHT41 init failed");
  }

  sht4.setPrecision(SHT4X_HIGH_PRECISION);
  sht4.setHeater(SHT4X_NO_HEATER);
}

inline bool readOneSensor(uint8_t ch, SensorNode &node) {
  sensors_event_t humidity, temp;

  tcaSelect(ch);
  delay(10);

  if (!sht4.getEvent(&humidity, &temp)) {
    node.valid = false;
    return false;
  }

  node.temperature = temp.temperature;
  node.humidity = humidity.relative_humidity;
  node.valid = true;
  return true;
}

inline void readAllSensors(SystemReadings &r) {
  // Your current channel mapping
  readOneSensor(0, r.ambient);   // Ambient
  readOneSensor(5, r.after_iec); // After IEC
  readOneSensor(4, r.after_dec); // After DEC
  readOneSensor(2, r.after_dx);  // After DX
}

#endif