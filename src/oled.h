#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

class OledUi {
 public:
  // Optional: set to 0 to use U8g2 default (recommended since your test works)
  // Set to 0x3C or 0x3D only if you really need to override.
  static constexpr uint8_t I2C_ADDR_7BIT_OVERRIDE = 0; // 0 = don't override
  static constexpr uint32_t WIFI_UPDATE_INTERVAL_MS = 3000;

  enum class GameState : uint8_t {
    LICHESS = 0,
    AI = 1,
    HUMAN = 2,
    SENSOR_TEST = 3,
    CALIBRATION = 4,
    IDLE = 5
  };

  OledUi();

  // Initializes Wire + OLED and shows boot image for showBootMs.
  // After boot image, it will draw the current UI (wifi + text).
  void begin(uint16_t showBootMs = 5200, uint32_t i2cClockHz = 0);

  // UI setters
  void setText(const String& s);     // long line, auto scroll ping-pong
  void setBodyText(const char* fmt, ...); // middle lines, printf-style
  void setGameState(GameState state);
  void setWifi(bool connected, int rssi);
  void updateWifiFromSystem(); // reads WiFi.status()/WiFi.RSSI()
  void startWifiStatusTask(uint32_t intervalMs = WIFI_UPDATE_INTERVAL_MS, UBaseType_t core = 1);

  // Call this frequently from loop() to animate scrolling.
  void tick();

  // Forces redraw immediately.
  void forceRedraw();

 private:
  // SSD1306 0.91" is usually 128x32.
  U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C u8g2;

  // UI state
  String text;
  String bodyText;
  String bodyText2;
  bool wifiConnected;
  int wifiRssi;
  GameState gameState;

  TaskHandle_t wifiTaskHandle;
  uint32_t wifiUpdateIntervalMs;
  SemaphoreHandle_t uiMutex;

  // Scroll state
  int scrollX;
  bool scrollLeft;
  uint32_t lastScrollMs;

  // Layout constants (128x32)
  static constexpr int DISP_W = 128;
  static constexpr int DISP_H = 32;

  static constexpr int WIFI_W = 14;
  static constexpr int PADDING = 1;
  static constexpr int STATUS_BASELINE_Y = 9;
  static constexpr int BODY_BASELINE_Y = 20;
  static constexpr int BODY2_BASELINE_Y = 26;
  static constexpr int TEXT_BASELINE_Y = 30;

  static constexpr uint16_t scrollIntervalMs = 35; // smaller=faster

  // Internals
  void showBootLogo(uint16_t showBootMs);
  void draw();
  void resetScroll();
  void updateScroll();
  void lockUi();
  void unlockUi();
  static void wifiStatusTask(void* param);

  int rssiToBars(int rssi) const;
  void drawWifiIndicator(int x, int y);
};
