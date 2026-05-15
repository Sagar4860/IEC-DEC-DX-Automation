#include <Wire.h>
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include "config.h"
#include "pins.h"
#include "system_state.h"
#include "data_models.h"
#include "pressure_sensor.h"
#include "multiplexer.h"
#include "psychrometrics.h"
#include "cooling_models.h"
#include "mode_selector.h"
#include "mode_control.h"
#include "comfort_manager.h"
#include "comfort_utils.h"
#include "mode_utils.h"

#include "sensors.h"
#include "power_meter.h"
#include "water_level.h"
#include "display_manager.h"
#include "logger.h"
#include "ac_ir.h"


// ================= IR RAW DATA =================


uint16_t powerOnRaw[] = {
4330,4420, 530,1620, 530,520, 530,1620, 530,1620,
530,520, 530,570, 530,1620, 480,570, 530,570,
480,1670, 480,570, 480,570, 530,1620, 530,1620,
480,620, 480,1620, 530,570, 530,520, 530,570,
480,1670, 480,1620, 530,1620, 530,1620, 530,1620,
530,1620, 480,1670, 480,1670, 480,570, 530,520,
530,570, 530,520, 480,620, 480,570, 530,570,
480,570, 530,520, 530,1620, 530,570, 480,570,
530,570, 480,1620, 530,1620, 480,1670, 530,1620,
530,520, 530,1620, 530,1620, 530,1620, 530,5220,

4330,4420, 480,1620, 530,570, 530,1620, 480,1670,
480,570, 530,520, 530,1620, 530,570, 480,570,
530,1620, 530,520, 530,570, 530,1620, 480,1670,
480,570, 530,1620, 530,520, 530,570, 480,620,
480,1620, 530,1620, 530,1620, 480,1670, 480,1670,
480,1670, 480,1670, 480,1620, 530,570, 480,570,
480,620, 480,570, 480,620, 480,570, 480,570,
530,570, 480,570, 480,1670, 480,620, 480,570,
480,620, 480,1620, 480,1670, 480,1670, 480,1670,
480,570, 480,1670, 480,1670, 480,1670, 480
};
uint16_t powerOffRaw[] = {
  4450,4300,
600,1600,550,500,550,1600,550,1600,
550,500,600,500,550,1600,550,500,
550,550,550,1550,600,500,550,500,
550,1600,550,1600,550,550,550,1550,
550,550,550,1600,550,1600,550,1550,
550,1600,550,550,550,1600,550,1550,
600,1550,550,550,550,500,550,550,
550,500,550,1600,550,500,550,550,
550,1600,550,1550,600,1550,550,550,
550,500,550,550,550,500,550,500,
600,500,550,500,550,550,550,1600,
550,1550,600,1550,550,1600,550,1600,
550,5150,
4400,4350,
600,1550,600,500,550,1600,550,1600,
550,500,550,500,600,1550,550,550,
550,500,550,1600,550,550,550,500,
550,1600,550,1600,550,500,550,1600,
550,500,550,1600,550,1600,550,1600,
550,1600,550,500,550,1600,550,1600,
550,1600,550,500,550,550,550,500,
550,500,550,1600,550,550,550,500,
550,1600,500,1650,550,1600,550,500,
550,500,600,450,600,500,550,500,
600,500,550,500,600,500,550,1550,
600,1550,600,1550,600,1550,550,1600,
550
};



uint16_t tempUpRaw[] = {
  // 🔴 paste your temp increase raw data here
4400,4350,
500,1650,500,550,550,1600,500,1650,
500,550,550,500,550,1650,500,550,
500,550,550,1600,500,550,550,550,
500,1650,500,1650,500,500,550,1650,
500,550,500,550,550,1600,550,1600,
500,1650,500,1650,500,1600,550,1600,
500,1650,500,550,550,500,550,550,
500,550,550,550,500,550,550,500,
550,550,500,550,550,500,550,550,
500,550,550,500,550,550,500,550,
550,1600,550,1600,500,1650,500,1650,
500,1650,500,1600,550,1600,500,1650,
500,5200,
4350,4400,
500,1650,500,550,550,1600,500,1650,
500,550,550,550,500,1650,500,550,
500,550,550,1600,500,600,500,550,
500,1650,500,1650,500,550,500,1650,
500,550,500,550,550,1600,550,1600,
500,1650,500,1650,500,1650,500,1600,
550,1600,500,1650,500,550,550,500,
550,550,500,550,550,500,550,550,
550,500,550,550,500,550,550,500,
550,550,500,550,550,500,550,550,
500,550,550,1600,550,1600,500,1600,
550,1600,550,1600,550,1600,550,1600,
550


};

uint16_t tempDownRaw[] = {
  // 🔴 paste your temp decrease raw data here
4400,4300,
600,1600,550,500,550,1600,550,1600,
550,500,550,550,550,1550,550,550,
550,500,550,1600,550,500,550,550,
550,1600,550,1550,550,550,550,1600,
550,500,550,500,550,1600,550,1600,
550,1600,550,1600,550,1550,550,1600,
550,1600,550,1600,550,500,550,550,
550,500,550,500,550,550,550,500,
550,550,550,500,550,500,550,1600,
550,550,550,500,550,500,550,550,
550,1550,600,1550,550,1600,550,550,
500,1600,550,1600,550,1600,550,1600,
550,5150,
4400,4300,
600,1600,550,500,550,1600,550,1600,
550,500,550,550,500,1600,550,500,
600,500,550,1600,550,500,550,550,
550,1550,550,1600,550,500,600,1550,
550,550,550,500,550,1600,550,1600,
550,1600,550,1550,550,1600,550,1600,
550,1600,550,1600,550,1600,550,1600,
550,500,550,500,550,500,600,500,
550,500,600,500,550,500,550,500,
600,500,550,1600,550,500,600,450,
600,500,550,500,600,1550,550,1600,
550,1600,500,550,550,1600,550,1600,
550,1550,550,1600,550

};
int ac_set_temp = 24;
bool ac_on = false;
unsigned long lastIR = 0;

const uint16_t tempUpRawLength =
sizeof(tempUpRaw) / sizeof(tempUpRaw[0]);
const uint16_t powerOnRawLength =
sizeof(powerOnRaw) / sizeof(powerOnRaw[0]);

const uint16_t powerOffRawLength =
sizeof(powerOffRaw) / sizeof(powerOffRaw[0]);

const uint16_t tempDownRawLength =
sizeof(tempDownRaw) / sizeof(tempDownRaw[0]);
// ================= MODE BUTTON ADD =================
#define MODE_BUTTON A2
bool isAutoMode = true;
bool lastModeButtonState = HIGH;
unsigned long lastACTempChange = 0;
unsigned long lastACPowerOn = 0;
// ================= GLOBAL OBJECTS =================
SystemState state;
SystemReadings readings;
RTC_DS3231 rtc;
Adafruit_BMP085 bmp;
// ================= TIMERS =================
unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;

// ================= HELPER =================
void updatePredictionForCurrentMode() {
  float predT = 0.0, predRH = 0.0;

  if (!readings.ambient.valid) {
    readings.prediction.valid = false;
    return;
  }

  switch (state.current_mode) {
    case MODE_DEC:
      calcDEC(readings.ambient.temperature, readings.ambient.humidity, predT, predRH);
      break;

    case MODE_IEC:
      calcIEC(readings.ambient.temperature, readings.ambient.humidity, predT, predRH);
      break;

    case MODE_IDEC:
      calcIDEC(readings.ambient.temperature, readings.ambient.humidity, predT, predRH);
      break;

    case MODE_IEC_DX:
      calcIECDX(readings.ambient.temperature, readings.ambient.humidity, predT, predRH);
      break;

    case MODE_OFF:
    default:
      predT = readings.ambient.temperature;
      predRH = readings.ambient.humidity;
      break;
  }

  readings.prediction.predicted_temp = predT;
  readings.prediction.predicted_rh   = predRH;
  readings.prediction.valid = true;
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  

  // ================= ADD =================
  pinMode(MODE_BUTTON, INPUT_PULLUP);

  Serial.println("=================================");
  Serial.println(" HYBRID COOLING SYSTEM STARTING");
  Serial.println("=================================");

  Wire.begin(I2C_SDA, I2C_SCL);
  if (!rtc.begin()) {
    Serial.println("RTC NOT FOUND");
  }
  delay(200);
  pinMode(RELAY_DEC, OUTPUT);
  pinMode(RELAY_IEC, OUTPUT);
  pinMode(RELAY_EXHAUST, OUTPUT);
  // pinMode(RELAY_DX, OUTPUT);

  setAllRelaysOff();

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  Serial.println("Initializing SD card...");

  if (!SD.begin(SD_CS)) {
    Serial.println("❌ SD INIT FAILED");
  } else {
    Serial.println("✅ SD INIT OK");
    initLogFile();
  }
  initPressureSensor();
  initSensors();
  initPowerMeter();
  initWaterLevelSensor();
  initAC();
  Serial.println("✅ Sensors initialized");

  initDisplay();
  Serial.println("✅ Display initialized");

  state.current_mode = MODE_OFF;
  state.comfort_achieved = false;
  scheduleFirstComfortCheck(millis());

  Serial.println("🚀 Hybrid Cooling System Started");
}

// ================= LOOP =================
void loop() {
  unsigned long now = millis();

  // ================= MODE BUTTON ADD =================
  bool currentState = digitalRead(MODE_BUTTON);

  if (lastModeButtonState == HIGH && currentState == LOW) {
    isAutoMode = !isAutoMode;

    Serial.println(isAutoMode ? "AUTO MODE" : "MANUAL MODE");

    applyMode(MODE_OFF);   // safety reset
    state.current_mode = MODE_OFF;
    delay(500);
  }

  lastModeButtonState = currentState;

  // =========================================================
  // 1) READ ALL DATA + LOG EVERY 1 SECOND
  // =========================================================
  if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
    lastSensorRead = now;

    readAllSensors(readings);
    readPowerData(readings.power);
    readWaterData(readings.water);
    readPressureData(readings);
    readings.timestamp = now;

    updatePredictionForCurrentMode();

    state.comfort_achieved = isComfortAchievedByMode(readings, state.current_mode);

    logSystemData(readings, state.current_mode, state.comfort_achieved);

    Serial.println("--------------------------------------------------");
    DateTime nowRTC = rtc.now();

    char serialTime[20];

    sprintf(serialTime, "%02d:%02d:%02d",
            nowRTC.hour(),
            nowRTC.minute(),
            nowRTC.second());

    Serial.print("Time: ");
    Serial.println(serialTime);

    Serial.print("Mode: ");
    Serial.print(modeToString(state.current_mode));
    Serial.print(" | System: ");
    Serial.println(isAutoMode ? "AUTO" : "MANUAL");

    Serial.print("Comfort: ");
    Serial.println(state.comfort_achieved ? "YES" : "NO");

    Serial.println(digitalRead(A0));
    delay(200);

    Serial.print("Ambient: ");
    Serial.print(readings.ambient.temperature);
    Serial.print(" C, ");
    Serial.print(readings.ambient.humidity);
    Serial.println(" %");

    Serial.print("IEC Out: ");
    Serial.print(readings.after_iec.temperature);
    Serial.print(" C, ");
    Serial.print(readings.after_iec.humidity);
    Serial.println(" %");

    Serial.print("DEC Out: ");
    Serial.print(readings.after_dec.temperature);
    Serial.print(" C, ");
    Serial.print(readings.after_dec.humidity);
    Serial.println(" %");

    Serial.print("DX Out: ");
    Serial.print(readings.after_dx.temperature);
    Serial.print(" C, ");
    Serial.print(readings.after_dx.humidity);
    Serial.println(" %");
    if (readings.pressure_valid) {

      Serial.print("Pressure: ");
      Serial.print(readings.pressure);
      Serial.println(" Pa");

      Serial.print("Altitude: ");
      Serial.print(readings.altitude);
      Serial.println(" m");
    }
    if (readings.power.valid) {
      Serial.print("Voltage: ");
      Serial.print(readings.power.voltage);
      Serial.println(" V");

      Serial.print("Current: ");
      Serial.print(readings.power.current);
      Serial.println(" A");

      Serial.print("Power: ");
      Serial.print(readings.power.power);
      Serial.println(" W");
    } else {
      Serial.println("PZEM -> ERR");
    }

    if (readings.water.valid) {
      Serial.print("Water Distance: ");
      Serial.print(readings.water.distance_cm);
      Serial.println(" cm");

      Serial.print("Water Level: ");
      Serial.print(readings.water.level_percent);
      Serial.println(" %");
    } else {
      Serial.println("Ultrasonic -> ERR");
    }
  }

  // =========================================================
  // 2) DISPLAY
  // =========================================================
  handleButton();
  updateDisplay(readings, state.current_mode, state.comfort_achieved);

  // ================= MANUAL MODE BLOCK =================
  if (!isAutoMode) {
    return;   // skip control logic ONLY
  }

  // =========================================================
  // AUTO LOGIC (UNCHANGED)
  // =========================================================

  if (readings.ambient.valid && readings.ambient.temperature <= TARGET_TEMP) {
    if (state.current_mode != MODE_OFF) {
      Serial.println("🌡 Ambient already comfortable -> Turning system OFF");

      applyMode(MODE_OFF);
      // 🔥 ADD THIS
      if (ac_on) {
        Serial.println("AC OFF via IR");
        acPowerOff();
      }
      state.current_mode = MODE_OFF;
      state.comfort_achieved = true;
      updatePredictionForCurrentMode();

      scheduleNormalComfortCheck(now);
    }

    return;
  }

  if (state.current_mode == MODE_OFF && readings.ambient.valid) {
    Serial.println("⚙️ System OFF but ambient > target -> Selecting mode");

    float predT = 0.0, predRH = 0.0;
    Mode startupMode = select_mode(
      readings.ambient.temperature,
      readings.ambient.humidity,
      predT,
      predRH
    );

    readings.prediction.predicted_temp = predT;
    readings.prediction.predicted_rh   = predRH;
    readings.prediction.valid = true;

    applyMode(startupMode);
    state.current_mode = startupMode;
    state.comfort_achieved = false;

    Serial.print("✅ Startup Mode Selected: ");
    Serial.println(modeToString(startupMode));

    scheduleFirstComfortCheck(now);
  }
  // ================= AC CONTROL =================
  if (state.current_mode == MODE_IEC_DX) {

    // Turn ON AC if not already ON
  if (!ac_on) {
    Serial.println("AC ON via IR");
    acPowerOn();

    lastACPowerOn = millis();
  }
  else {

    float desiredTemp = TARGET_TEMP;

    if (millis() - lastACTempChange > 15000 &&
        readings.ambient.temperature > desiredTemp + 1) {

        if (ac_set_temp > 18) {
            Serial.println("AC TEMP DOWN");
            acTempDown();
            lastACTempChange = millis();
        }
    }

    else if (readings.ambient.temperature < desiredTemp - 1) {

        if (ac_set_temp < 28) {
            Serial.println("AC TEMP UP");
            acTempUp();
            lastACTempChange = millis();
        }
    }
  }

    float desiredTemp = TARGET_TEMP;

    // Need more cooling → decrease AC temp
    if (millis() - lastACTempChange > 15000 &&
    readings.ambient.temperature > desiredTemp + 1) {
      if (ac_set_temp > 18) {
        Serial.println("AC TEMP DOWN");
        acTempDown();
        lastACTempChange = millis();
      }
    }

    // Too cold → increase AC temp
    else if (readings.ambient.temperature < desiredTemp - 1) {
      if (ac_set_temp < 28) {
        Serial.println("AC TEMP UP");
        acTempUp();
        lastACTempChange = millis();
      }
    }
  }

  if (shouldCheckComfort(now)) {

    Serial.println("🧠 Comfort check triggered");

    bool comfortable = isComfortAchievedByMode(readings, state.current_mode);

    if (!state.first_check_done) {

      if (!comfortable) {

        float predT = 0.0, predRH = 0.0;
        Mode newMode = select_mode(
          readings.ambient.temperature,
          readings.ambient.humidity,
          predT,
          predRH
        );

        readings.prediction.predicted_temp = predT;
        readings.prediction.predicted_rh   = predRH;
        readings.prediction.valid = true;

        if (newMode != state.current_mode) {
          applyMode(newMode);
          state.current_mode = newMode;
        }

        scheduleFirstComfortCheck(now);
      } else {
        scheduleNormalComfortCheck(now);
      }
    }

    else {

      if (!comfortable) {

        float predT = 0.0, predRH = 0.0;
        Mode newMode = select_mode(
          readings.ambient.temperature,
          readings.ambient.humidity,
          predT,
          predRH
        );

        readings.prediction.predicted_temp = predT;
        readings.prediction.predicted_rh   = predRH;
        readings.prediction.valid = true;

        if (newMode != state.current_mode) {
          applyMode(newMode);
          state.current_mode = newMode;
        }
      }

      scheduleNormalComfortCheck(now);
    }
  }
// ================= SAFETY: TURN OFF AC IF MODE CHANGES =================
static bool acWasRunning = false;

if (state.current_mode == MODE_IEC_DX) {
  acWasRunning = true;
}
else if (acWasRunning && ac_on) {
  Serial.println("AC OFF (Mode changed)");
  acPowerOff();

  acWasRunning = false;
}
}