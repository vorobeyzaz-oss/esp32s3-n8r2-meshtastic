#pragma once

// --- Основные настройки для ESP32-S3 N8R2 ---
// #define HW_VENDOR meshtastic_HardwareModel_ESP32S3_DEVKITC_1
#define I2C_SDA 8  // надпись на плате: 8  (SDA для OLED)
#define I2C_SCL 9  // надпись на плате: 9  (SCL для OLED)

// --- Настройки LoRa-модуля SX1262 (DX-PJ27 / DX-LR30 / E22-900M22S) ---
#define USE_SX1262

#define LORA_SCK   14  // плата: 14
#define LORA_MISO  47  // плата: 47
#define LORA_MOSI  21  // плата: 21
#define LORA_CS    13  // плата: 13
#define LORA_DIO1   4  // плата: 4  (было 44 = RX/UART0)
#define LORA_BUSY   5  // плата: 5  (было 43 = TX/UART0)
#define LORA_RESET  6  // плата: 6  (было 48 = RGB LED)

#define SX126X_CS    LORA_CS
#define SX126X_DIO1  LORA_DIO1
#define SX126X_RESET LORA_RESET
#define SX126X_BUSY  LORA_BUSY

// --- Управление приемом/передачей ---
#define SX126X_DIO2_AS_RF_SWITCH

// --- Дисплей ---
#define HAS_SCREEN 1
#define USE_SSD1306
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// --- Кнопка (опционально) ---
// #define BUTTON_PIN 0
