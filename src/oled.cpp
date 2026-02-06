#include "oled.h"
#include "config.h"
#include <Arduino.h>
#include <stdarg.h>
#include <WiFi.h>
#include <Wire.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

// -------- Boot bitmap (XBM / 1-bit) --------
// Size: 128x32 (full screen on 0.91" 128x32 SSD1306).
// It was generated using https://javl.github.io/image2cpp/
// Important: select "swap" option

const unsigned char boot_logo_bits[] PROGMEM = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x45, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xc7, 0xff, 0xff, 0xf9, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0f, 0xff, 0x87, 0xff, 0xff,
    0xff, 0x00, 0xfe, 0x3f, 0xc0, 0x3f, 0xc0, 0x03, 0x07, 0x06, 0xc0, 0x03, 0xfc, 0x00, 0xfe, 0xff,
    0x3f, 0x00, 0xf8, 0x0f, 0x80, 0x1f, 0x80, 0x03, 0x07, 0x02, 0xc0, 0x00, 0x78, 0x00, 0xfc, 0xff,
    0x3f, 0x00, 0xf8, 0x0f, 0x00, 0x0f, 0x00, 0x03, 0x07, 0x02, 0xc0, 0x00, 0x30, 0x00, 0xf8, 0xff,
    0x3f, 0x00, 0xf8, 0x07, 0x00, 0x07, 0x00, 0x03, 0x07, 0x02, 0x40, 0x20, 0x30, 0x10, 0xf8, 0xff,
    0x3f, 0x00, 0xf8, 0x03, 0x07, 0x06, 0x06, 0x02, 0x07, 0x02, 0x7f, 0x70, 0x30, 0x38, 0xf8, 0xff,
    0x7f, 0x00, 0xfc, 0x03, 0x0f, 0x06, 0x06, 0x02, 0x07, 0x02, 0x7f, 0xe0, 0x3f, 0xf0, 0xff, 0xff,
    0x7f, 0x00, 0xfc, 0x03, 0x0f, 0x06, 0xff, 0x03, 0x00, 0x02, 0x62, 0x00, 0x3e, 0x00, 0xff, 0xff,
    0xff, 0x00, 0xfe, 0x03, 0x0f, 0x02, 0xff, 0x03, 0x00, 0x02, 0x60, 0x00, 0x38, 0x00, 0xfc, 0xff,
    0xff, 0x00, 0xfe, 0x03, 0x0f, 0x02, 0xff, 0x03, 0x00, 0x02, 0xe0, 0x00, 0x70, 0x00, 0xf8, 0xff,
    0xff, 0x00, 0xfe, 0x83, 0x0f, 0x02, 0xff, 0x03, 0x00, 0x02, 0xe0, 0x03, 0xf0, 0x00, 0xf8, 0xff,
    0xff, 0x00, 0xfe, 0x03, 0x0f, 0x06, 0xff, 0x03, 0x00, 0x02, 0xff, 0x1f, 0xe0, 0x0f, 0xf0, 0xff,
    0x7f, 0x00, 0xfc, 0x03, 0x0f, 0x06, 0x06, 0x02, 0x07, 0x02, 0xff, 0x7f, 0xe0, 0x3f, 0xf0, 0xff,
    0x3f, 0x00, 0xf8, 0x03, 0x07, 0x06, 0x06, 0x02, 0x07, 0x02, 0x7f, 0x70, 0x20, 0x38, 0xf0, 0xff,
    0x3f, 0x00, 0xf8, 0x07, 0x00, 0x07, 0x00, 0x03, 0x07, 0x02, 0x40, 0x20, 0x30, 0x10, 0xf8, 0xff,
    0x7f, 0x00, 0xfc, 0x07, 0x00, 0x0f, 0x00, 0x03, 0x07, 0x02, 0x40, 0x00, 0x30, 0x00, 0xf8, 0xff,
    0xff, 0x01, 0xff, 0x0f, 0x80, 0x1f, 0x80, 0x03, 0x07, 0x02, 0xc0, 0x00, 0x78, 0x00, 0xfc, 0xff,
    0xff, 0x01, 0xff, 0x3f, 0xe0, 0x3f, 0xc0, 0x03, 0x07, 0x02, 0xc0, 0x01, 0xfe, 0x00, 0xff, 0xff,
    0xff, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x00, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x00, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x00, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

OledUi::OledUi()
    : u8g2(U8G2_R0, U8X8_PIN_NONE),
      text(""),
      bodyText(""),
      bodyText2(""),
      wifiConnected(false),
      wifiRssi(-127),
      gameState(GameState::HUMAN),
      wifiTaskHandle(nullptr),
      wifiUpdateIntervalMs(WIFI_UPDATE_INTERVAL_MS),
      uiMutex(nullptr),
      scrollX(0),
      scrollLeft(true),
      lastScrollMs(0) {}

void OledUi::begin(uint16_t showBootMs, uint32_t i2cClockHz) {
  // Give peripherals a moment after boot
  delay(50);

  // Re-init I2C cleanly (helps if something touched Wire earlier)
#if defined(ESP32)
  Wire.end();
  delay(10);
#endif

  Wire.begin(I2C_SDA, I2C_SCL);
  if (i2cClockHz > 0) {
    Wire.setClock(i2cClockHz);
  }

  // --- I2C scan (prints found devices) ---
  uint8_t foundAddr = 0;
  uint8_t foundCount = 0;

  // Prefer the common SSD1306 addresses first
  const uint8_t preferred[] = {0x3C, 0x3D};
  for (uint8_t i = 0; i < sizeof(preferred); ++i) {
    Wire.beginTransmission(preferred[i]);
    if (Wire.endTransmission() == 0) {
      foundAddr = preferred[i];
      foundCount = 1;
      break;
    }
  }

  if (foundAddr == 0) {
    for (uint8_t addr = 1; addr < 127; ++addr) {
      Wire.beginTransmission(addr);
      if (Wire.endTransmission() == 0) {
        if (foundAddr == 0) foundAddr = addr;
        foundCount++;
      }
    }
  }

  Serial.printf("[OLED] I2C SDA=%u SCL=%u clock=%lu\n", I2C_SDA, I2C_SCL, (unsigned long)(i2cClockHz ? i2cClockHz : 0));
  if (foundCount == 0) {
    Serial.println("[OLED] No I2C devices found. Check wiring/power.");
  } else {
    Serial.printf("[OLED] Found %u I2C device(s). Using 0x%02X\n", (unsigned)foundCount, (unsigned)foundAddr);
  }

  // IMPORTANT: set address BEFORE begin(), but only when we actually detected something.
  // Some modules work with u8g2 defaults; this makes it explicit and stable.
  if (foundAddr != 0) {
    u8g2.setI2CAddress(foundAddr << 1); // u8g2 expects 8-bit address
  }

  u8g2.begin();
  u8g2.setPowerSave(0);

  // Switch to tiny font for the status line
  u8g2.setFont(u8g2_font_4x6_tr);

  // Optional boot logo
  if (showBootMs > 0) {
    showBootLogo(showBootMs);
  }

  resetScroll();
  draw();

  if (uiMutex == nullptr) {
    uiMutex = xSemaphoreCreateMutex();
  }
  startWifiStatusTask();
}

void OledUi::setText(const String& s) {
  text = s;
  resetScroll();
  draw();
}

void OledUi::setBodyText(const char* fmt, ...) {
  char buffer[160];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buffer, sizeof(buffer), fmt, args);
  va_end(args);

  String textValue = String(buffer);
  textValue.trim();

  String line1 = "";
  String line2 = "";

  lockUi();
  u8g2.setFont(u8g2_font_5x7_tr);
  const int maxWidth = DISP_W - 2 * PADDING;

  if (textValue.length() > 0) {
    const int newlineIndex = textValue.indexOf('\n');
    if (newlineIndex >= 0) {
      line1 = textValue.substring(0, newlineIndex);
      line2 = textValue.substring(newlineIndex + 1);
      line1.trim();
      line2.trim();
    } else if (u8g2.getStrWidth(textValue.c_str()) <= maxWidth) {
      line1 = textValue;
    } else {
      int splitIndex = -1;
      int lastSpace = -1;
      for (int i = 0; i < textValue.length(); i++) {
        if (textValue[i] == ' ')
          lastSpace = i;
        String sub = textValue.substring(0, i + 1);
        if (u8g2.getStrWidth(sub.c_str()) > maxWidth) {
          splitIndex = (lastSpace >= 0) ? lastSpace : i - 1;
          if (splitIndex < 0)
            splitIndex = 0;
          break;
        }
      }
      if (splitIndex < 0)
        splitIndex = textValue.length() - 1;

      line1 = textValue.substring(0, splitIndex + 1);
      line1.trim();
      line2 = textValue.substring(splitIndex + 1);
      line2.trim();
    }
  }

  unlockUi();

  bodyText = line1;
  bodyText2 = line2;
  draw();
}

void OledUi::setGameState(GameState state) {
  gameState = state;
  draw();
}

void OledUi::setWifi(bool connected, int rssi) {
  wifiConnected = connected;
  wifiRssi = rssi;
  draw();
}

void OledUi::updateWifiFromSystem() {
  const bool connected = (WiFi.status() == WL_CONNECTED);
  const int rssi = connected ? WiFi.RSSI() : -127;
  wifiConnected = connected;
  wifiRssi = rssi;
}

void OledUi::startWifiStatusTask(uint32_t intervalMs, UBaseType_t core) {
  if (wifiTaskHandle != nullptr) {
    return;
  }
  wifiUpdateIntervalMs = intervalMs;
  xTaskCreatePinnedToCore(wifiStatusTask, "OledWifi", 3072, this, 1, &wifiTaskHandle, core);
}

void OledUi::tick() {
  const uint32_t now = millis();
  if (now - lastScrollMs >= scrollIntervalMs) {
    lastScrollMs = now;
    updateScroll();
    draw();
  }
}

void OledUi::forceRedraw() {
  draw();
}

void OledUi::showBootLogo(uint16_t showBootMs) {
  lockUi();
  u8g2.clearBuffer();
  // Center 128x32 on 128x32 (full screen)
  const int x = (DISP_W - 128) / 2;
  const int y = 0;
  u8g2.drawXBMP(x, y, 128, 32, boot_logo_bits);

  u8g2.sendBuffer();
  unlockUi();
  delay(showBootMs);
}

int OledUi::rssiToBars(int rssi) const {
  if (rssi >= -55) return 4;
  if (rssi >= -67) return 3;
  if (rssi >= -75) return 2;
  if (rssi >= -85) return 1;
  return 0;
}

void OledUi::drawWifiIndicator(int x, int y) {
  const int bars = wifiConnected ? rssiToBars(wifiRssi) : 0;

  const int baseY = y + 8;
  const int barW = 2;
  const int gap = 1;

  for (int i = 0; i < 4; i++) {
    const int h = (i + 1) * 2; // 2,4,6,8
    const int bx = x + i * (barW + gap);
    const int by = baseY - h;

    if (wifiConnected && i < bars)
      u8g2.drawBox(bx, by, barW, h);
    else
      u8g2.drawFrame(bx, by, barW, h);
  }

  // No-signal: draw X over the indicator
  if (!wifiConnected) {
    u8g2.drawLine(x, y, x + WIFI_W - 2, y + 8);
    u8g2.drawLine(x + WIFI_W - 2, y, x, y + 8);
  }
}

void OledUi::resetScroll() {
  scrollX = 0;
  scrollLeft = true;
  lastScrollMs = millis();
}

void OledUi::updateScroll() {
  lockUi();
  // Ensure width measurement uses the same font as drawing
  u8g2.setFont(u8g2_font_4x6_tr);
  const int textAreaW = DISP_W - (PADDING * 2);

  const int textW = u8g2.getUTF8Width(text.c_str());
  if (textW <= textAreaW) {
    scrollX = 0;
    unlockUi();
    return;
  }

  const int minX = textAreaW - textW; // negative
  const int maxX = 0;

  if (scrollLeft) {
    scrollX -= 1;
    if (scrollX <= minX) {
      scrollX = minX;
      scrollLeft = false;
    }
  } else {
    scrollX += 1;
    if (scrollX >= maxX) {
      scrollX = maxX;
      scrollLeft = true;
    }
  }
  unlockUi();
}

void OledUi::draw() {
  lockUi();
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_4x6_tr);

  // WiFi indicator at top-right
  drawWifiIndicator(DISP_W - WIFI_W - PADDING, PADDING);

  // Status row (left)
  u8g2.setFont(u8g2_font_6x10_tr);
  const char* gameText = "HUMAN";
  switch (gameState) {
    case GameState::LICHESS:
      gameText = "LICHESS";
      break;
    case GameState::AI:
      gameText = "AI";
      break;
    case GameState::HUMAN:
      gameText = "HUMAN";
      break;
    case GameState::SENSOR_TEST:
      gameText = "SENSOR TEST";
      break;
    case GameState::CALIBRATION:
      gameText = "CALIBRATION";
      break;
    case GameState::IDLE:
      gameText = "IDLE";
      break;
  }
  u8g2.drawStr(PADDING, STATUS_BASELINE_Y, gameText);

  // Middle custom text (tiny font)
  u8g2.setFont(u8g2_font_5x7_tr);
  if (bodyText.length() > 0) {
    u8g2.drawStr(PADDING, BODY_BASELINE_Y, bodyText.c_str());
  }
  if (bodyText2.length() > 0) {
    u8g2.drawStr(PADDING, BODY2_BASELINE_Y, bodyText2.c_str());
  }

  // Bottom single line text (tiny font, scrolling)
  const int textX = PADDING + scrollX;
  u8g2.drawStr(textX, TEXT_BASELINE_Y, text.c_str());

  // (Debug frame removed)

  u8g2.sendBuffer();
  unlockUi();
}

void OledUi::lockUi() {
  if (uiMutex != nullptr) {
    xSemaphoreTake(uiMutex, portMAX_DELAY);
  }
}

void OledUi::unlockUi() {
  if (uiMutex != nullptr) {
    xSemaphoreGive(uiMutex);
  }
}

void OledUi::wifiStatusTask(void* param) {
  OledUi* self = static_cast<OledUi*>(param);
  for (;;) {
    self->updateWifiFromSystem();
    self->forceRedraw();
    vTaskDelay(pdMS_TO_TICKS(self->wifiUpdateIntervalMs));
  }
}
