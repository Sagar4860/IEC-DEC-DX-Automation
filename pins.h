// pins.h
#ifndef PINS_H
#define PINS_H

// =============================
// I2C
// =============================
#define I2C_SDA A4
#define I2C_SCL A5

// =============================
// TCA9548A
// =============================
#define TCAADDR 0x70

// =============================
// OLED
// =============================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// =============================
// RELAYS
// =============================
#define RELAY_DEC      D4
#define RELAY_IEC      D5
#define RELAY_EXHAUST  D6
// #define RELAY_DX       D7

// =============================
// ULTRASONIC
// =============================
#define ULTRASONIC_TRIG D8
#define ULTRASONIC_ECHO D9

// =============================
// SD CARD (EXPLICIT SPI PINS)
// =============================
#define SD_CS   D10
#define SD_MOSI D11
#define SD_MISO D12
#define SD_SCK  D13

// =============================
// PZEM UART
// PZEM RX -> D3
// PZEM TX -> D2
// =============================
#define PZEM_RX_PIN D2
#define PZEM_TX_PIN D3

#endif