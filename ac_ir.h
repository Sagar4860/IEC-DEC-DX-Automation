#ifndef AC_IR_H
#define AC_IR_H

#include <IRremote.hpp>

#define IR_SEND_PIN 7

// ================= GLOBAL AC STATE =================
extern int ac_set_temp;
extern bool ac_on;
extern unsigned long lastIR;

// ================= RAW ARRAYS =================
extern uint16_t powerOnRaw[];
extern uint16_t powerOffRaw[];

extern uint16_t tempUpRaw[];
extern uint16_t tempDownRaw[];

extern const uint16_t powerOnRawLength;
extern const uint16_t powerOffRawLength;

extern const uint16_t tempUpRawLength;
extern const uint16_t tempDownRawLength;

// ================= INIT =================
inline void initAC() {
  IrSender.begin(IR_SEND_PIN);
}

// ================= POWER ON =================
inline void acPowerOn() {

  if (ac_on) return;

  if (lastIR != 0 && millis() - lastIR < 5000) return;

  Serial.println("Sending AC ON");

  for (int i = 0; i < 6; i++) {

    IrSender.sendRaw(powerOnRaw, powerOnRawLength, 38);

    delay(120);
  }

  ac_on = true;
  lastIR = millis();
}

// ================= POWER OFF =================
inline void acPowerOff() {

  if (!ac_on) return;

  if (lastIR != 0 && millis() - lastIR < 3000) return;

  Serial.println("Sending AC OFF");

  for (int i = 0; i < 6; i++) {

    IrSender.sendRaw(powerOffRaw, powerOffRawLength, 38);

    delay(120);
  }

  ac_on = false;
  lastIR = millis();
}

// ================= TEMP UP =================
inline void acTempUp() {

  if (!ac_on) return;

  if (lastIR != 0 && millis() - lastIR < 3000) return;

  for (int i = 0; i < 3; i++) {
      IrSender.sendRaw(tempDownRaw, tempDownRawLength, 38);
      delay(120);
  }
  delay(1500);

  ac_set_temp++;
  lastIR = millis();
}

// ================= TEMP DOWN =================
inline void acTempDown() {

  if (!ac_on) return;

  if (millis() - lastIR < 3000) return;

  for (int i = 0; i < 3; i++) {
    IrSender.sendRaw(tempUpRaw, tempUpRawLength, 38);
    delay(120);
  }

  delay(1500);

  ac_set_temp--;
  lastIR = millis();
}

#endif