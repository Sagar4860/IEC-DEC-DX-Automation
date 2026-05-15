#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_SSD1306.h>
#include "pins.h"
#include "data_models.h"
#include "system_state.h"
#include "mode_utils.h"
#include "multiplexer.h"

// ================= OLED =================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= PAGE CONTROL =================
int page = 0;

// ================= BUTTON =================
#define BUTTON_PIN A0

bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;

// ================= INIT =================
inline void initDisplay() {
  tcaDisable(); // OLED on main bus

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("❌ OLED init failed");
    while (1);
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("System Starting...");
  display.display();
  delay(1000);
}

// ================= BUTTON HANDLER =================
inline void handleButton() {
  static bool lastState = HIGH;
  bool currentState = digitalRead(BUTTON_PIN);

  if (lastState == HIGH && currentState == LOW) {
    Serial.println("BUTTON PRESSED");
    page++;
    if (page > 6) page = 0;

    delay(250); // simple debounce
  }

  lastState = currentState;
}

// ================= DISPLAY PAGES =================
inline void showSensorPage(const char* title, const SensorNode &s) {
  tcaDisable();
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println(title);

  if (s.valid) {
    display.setCursor(0, 20);
    display.print("Temp: ");
    display.print(s.temperature, 2);
    display.println(" C");

    display.print("RH  : ");
    display.print(s.humidity, 2);
    display.println(" %");
  } else {
    display.setCursor(0, 20);
    display.println("Sensor Error");
  }

  display.display();
}

inline void showPowerPage(const PowerData &p) {
  tcaDisable();
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("Power Data");

  if (p.valid) {
    display.setCursor(0, 15);
    display.print("V: "); display.println(p.voltage, 1);
    display.print("I: "); display.println(p.current, 2);
    display.print("P: "); display.println(p.power, 1);
  } else {
    display.setCursor(0, 20);
    display.println("PZEM Error");
  }

  display.display();
}

inline void showWaterPage(const WaterData &w) {
  tcaDisable();
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("Water Level");

  if (w.valid) {
    display.setCursor(0, 20);
    display.print("Dist: ");
    display.print(w.distance_cm, 1);
    display.println(" cm");

    display.print("Level: ");
    display.print(w.level_percent, 1);
    display.println(" %");
  } else {
    display.setCursor(0, 20);
    display.println("Ultrasonic Err");
  }

  display.display();
}

inline void showModePage(Mode mode, bool comfort, const PredictionData &pred) {
  tcaDisable();
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("System Mode");

  display.setCursor(0, 15);
  display.print("Mode: ");
  display.println(modeToString(mode));

  display.print("Comfort: ");
  display.println(comfort ? "YES" : "NO");

  if (pred.valid) {
    display.print("Pred T: ");
    display.println(pred.predicted_temp, 1);
  }

  display.display();
}

// ================= MAIN DISPLAY =================
inline void updateDisplay(const SystemReadings &r, Mode mode, bool comfort) {

  switch (page) {
    case 0: showSensorPage("Ambient", r.ambient); break;
    case 1: showSensorPage("After IEC", r.after_iec); break;
    case 2: showSensorPage("After DEC", r.after_dec); break;
    case 3: showSensorPage("After DX", r.after_dx); break;
    case 4: showPowerPage(r.power); break;
    case 5: showWaterPage(r.water); break;
    case 6: showModePage(mode, comfort, r.prediction); break;
  }
}

#endif