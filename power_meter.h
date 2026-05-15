// power_meter.h

#ifndef POWER_METER_H
#define POWER_METER_H

#include <PZEM004Tv30.h>
#include "pins.h"
#include "data_models.h"

// Nano ESP32 supports HardwareSerial
HardwareSerial pzemSerial(1);
PZEM004Tv30 pzem(pzemSerial, PZEM_RX_PIN, PZEM_TX_PIN);

inline void initPowerMeter() {
  pzemSerial.begin(9600, SERIAL_8N1, PZEM_RX_PIN, PZEM_TX_PIN);
  Serial.println("✅ PZEM initialized");
}

inline void readPowerData(PowerData &p) {
  float voltage = pzem.voltage();
  float current = pzem.current();
  float power   = pzem.power();
  float energy  = pzem.energy();

  // ---------------- DEBUG ----------------
  Serial.println("----- PZEM DEBUG -----");
  Serial.print("Voltage raw: "); Serial.println(voltage);
  Serial.print("Current raw: "); Serial.println(current);
  Serial.print("Power raw  : "); Serial.println(power);
  Serial.print("Energy raw : "); Serial.println(energy);

  // =====================================================
  // If ALL are NaN => communication failure / not connected
  // If values are real numbers (even all 0) => valid
  // =====================================================
  bool allNan = isnan(voltage) && isnan(current) && isnan(power) && isnan(energy);

  if (allNan) {
    p.valid = false;
    p.voltage = 0;
    p.current = 0;
    p.power = 0;
    p.energy = 0;

    Serial.println("❌ PZEM NOT CONNECTED / COMM FAIL");
    return;
  }

  // If some values are NaN but communication exists, replace with 0
  if (isnan(voltage)) voltage = 0.0;
  if (isnan(current)) current = 0.0;
  if (isnan(power))   power   = 0.0;
  if (isnan(energy))  energy  = 0.0;

  p.voltage = voltage;
  p.current = current;
  p.power   = power;
  p.energy  = energy;
  p.valid   = true;

  Serial.println("✅ PZEM COMMUNICATION OK");
}
#endif