#pragma once

#include "config.h"
#include <Arduino.h>
#include <atomic>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

class BoardDriver;

class TouchButton {
 public:
  enum class Event : uint8_t {
    None = 0,
    ShortPress = 1,
    LongPress = 2,
  };

  TouchButton(BoardDriver* bd,
              uint8_t pin = TOUCH_PIN,
              uint32_t pollMs = 20,
              uint32_t debounceMs = 50,
              uint32_t longPressMs = 5000);

  void begin(UBaseType_t core = 1);

  void armCancel(bool armed);
  bool takeShortPress();
  bool takeLongPress();
  Event pollForEvent();
  bool isCancelRequested() const;
  void clearCancel();

 private:
  static void taskEntry(void* param);
  void taskLoop();

  BoardDriver* boardDriver;
  uint8_t pin;
  uint32_t pollMs;
  uint32_t debounceMs;
  uint32_t longPressMs;
  TaskHandle_t taskHandle;

  std::atomic<bool> shortPressEvent;
  std::atomic<bool> longPressEvent;
  std::atomic<bool> cancelRequested;
  std::atomic<bool> cancelArmed;
  std::atomic<bool> resetRequested;

  bool lastStableState;
  uint32_t lastChangeMs;
  uint32_t pressStartMs;
  bool longPressFired;
};
