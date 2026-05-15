#ifndef LOGGER_H
#define LOGGER_H
#include <RTClib.h>
#include <SD.h>
#include "data_models.h"
#include "system_state.h"
#include "mode_utils.h"
#include "ac_ir.h"
// =============================
// INIT FILE
// =============================
extern RTC_DS3231 rtc;
inline void initLogFile() {
  Serial.println("Init log file...");

  if (!SD.exists("/data1.csv")) {
    File file = SD.open("/data1.csv", FILE_APPEND);

    if (file) {
      file.println("Time_s,Mode,Comfort,Amb_T,Amb_RH,IEC_T,IEC_RH,DEC_T,DEC_RH,DX_T,DX_RH,Pred_T,Pred_RH,Voltage,Current,Power,Energy,Water_cm,Water_pct,Pressure,Altitude,AC_On,AC_SetTemp");
      file.flush();
      delay(50);   // 🔥 important
      file.close();
      Serial.println("✅ data.csv created");
    } else {
      Serial.println("❌ Failed to create data.csv");
    }
  } else {
    Serial.println("📁 data.csv exists");
  }
}

// =============================
// PRINT HELPER
// =============================
inline void printValueOrNA(File &file, float value, bool valid, int decimals = 2) {
  if (valid) file.print(value, decimals);
  else file.print("NA");
}

// =============================
// LOG DATA (ULTRA STABLE)
// =============================
inline void logSystemData(const SystemReadings &r, Mode mode, bool comfort) {

  File file;

  // 🔥 retry logic (VERY IMPORTANT)
  for (int i = 0; i < 3; i++) {
    file = SD.open("/data1.csv", FILE_APPEND);
    if (file) break;
    delay(50);
  }

  if (!file) {
    Serial.println("❌ Open failed after retries");
    return;
  }

  // move to end safely
  // file.seek(file.size());

  DateTime now = rtc.now();

  char timeStr[20];

  sprintf(timeStr, "%02d-%02d-%04d %02d:%02d:%02d",
          now.day(),
          now.month(),
          now.year(),
          now.hour(),
          now.minute(),
          now.second());

  file.print(timeStr); file.print(",");
  file.print(modeToString(mode)); file.print(",");
  file.print(comfort ? 1 : 0); file.print(",");

  printValueOrNA(file, r.ambient.temperature, r.ambient.valid); file.print(",");
  printValueOrNA(file, r.ambient.humidity, r.ambient.valid); file.print(",");

  printValueOrNA(file, r.after_iec.temperature, r.after_iec.valid); file.print(",");
  printValueOrNA(file, r.after_iec.humidity, r.after_iec.valid); file.print(",");

  printValueOrNA(file, r.after_dec.temperature, r.after_dec.valid); file.print(",");
  printValueOrNA(file, r.after_dec.humidity, r.after_dec.valid); file.print(",");

  printValueOrNA(file, r.after_dx.temperature, r.after_dx.valid); file.print(",");
  printValueOrNA(file, r.after_dx.humidity, r.after_dx.valid); file.print(",");

  printValueOrNA(file, r.prediction.predicted_temp, r.prediction.valid); file.print(",");
  printValueOrNA(file, r.prediction.predicted_rh, r.prediction.valid); file.print(",");

  printValueOrNA(file, r.power.voltage, r.power.valid); file.print(",");
  printValueOrNA(file, r.power.current, r.power.valid); file.print(",");
  printValueOrNA(file, r.power.power, r.power.valid); file.print(",");
  printValueOrNA(file, r.power.energy, r.power.valid); file.print(",");

  printValueOrNA(file, r.water.distance_cm, r.water.valid); file.print(",");
  printValueOrNA(file, r.water.level_percent, r.water.valid); file.print(",");
  if (r.pressure_valid) {
    file.print(r.pressure);
  }
  else {
    file.print("NA");
  }

  file.print(",");

  if (r.pressure_valid) {
    file.print(r.altitude);
  }
  else {
    file.print("NA");
  }

  file.print(",");
  // 🔥 AC DATA
  file.print(ac_on ? 1 : 0); file.print(",");
  file.print(ac_set_temp);
    

  file.println();

  file.flush();     // 🔥 force write
  delay(20);        // 🔥 CRITICAL (gives SD time)
  file.close();

  Serial.println("💾 Logged OK");
}

#endif