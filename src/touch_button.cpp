#include "touch_button.h"
#include "board_driver.h"
#include <Arduino.h>

TouchButton::TouchButton(BoardDriver* bd,
                         uint8_t pin,
                         uint32_t pollMs,
                         uint32_t debounceMs,
                         uint32_t longPressMs)
    : boardDriver(bd),
      pin(pin),
      pollMs(pollMs),
      debounceMs(debounceMs),
      longPressMs(longPressMs),
      taskHandle(nullptr),
      shortPressEvent(false),
      longPressEvent(false),
      cancelRequested(false),
      cancelArmed(false),
      resetRequested(false),
      lastStableState(false),
      lastChangeMs(0),
      pressStartMs(0),
      longPressFired(false) {}

void TouchButton::begin(UBaseType_t core) {
  if (taskHandle != nullptr)
    return;

  pinMode(pin, INPUT);
  xTaskCreatePinnedToCore(taskEntry, "TouchButton", 2048, this, 1, &taskHandle, core);
}

void TouchButton::armCancel(bool armed) {
  cancelArmed.store(armed);
  if (armed) {
    resetRequested.store(true);
  } else {
    cancelRequested.store(false);
  }
}

bool TouchButton::takeShortPress() {
  return shortPressEvent.exchange(false);
}

bool TouchButton::takeLongPress() {
  return longPressEvent.exchange(false);
}

TouchButton::Event TouchButton::pollForEvent() {
  if (takeLongPress())
    return Event::LongPress;
  if (takeShortPress())
    return Event::ShortPress;
  return Event::None;
}

bool TouchButton::isCancelRequested() const {
  return cancelRequested.load();
}

void TouchButton::clearCancel() {
  cancelRequested.store(false);
}

void TouchButton::taskEntry(void* param) {
  static_cast<TouchButton*>(param)->taskLoop();
}

void TouchButton::taskLoop() {
  bool lastRead = digitalRead(pin);
  lastStableState = lastRead;
  lastChangeMs = millis();
  bool requireReleaseBeforePress = false;

  while (true) {
    const uint32_t now = millis();
    const bool read = digitalRead(pin);

    if (resetRequested.exchange(false)) {
      shortPressEvent.store(false);
      longPressEvent.store(false);
      cancelRequested.store(false);
      longPressFired = false;
      pressStartMs = now;
      requireReleaseBeforePress = lastStableState;
    }

    if (read != lastRead) {
      lastRead = read;
      lastChangeMs = now;
    }

    if (read != lastStableState && (now - lastChangeMs) >= debounceMs) {
      lastStableState = read;
      if (lastStableState) {
        if (!requireReleaseBeforePress) {
          pressStartMs = now;
          longPressFired = false;
        }
      } else {
        if (requireReleaseBeforePress) {
          requireReleaseBeforePress = false;
        } else if (!longPressFired) {
          shortPressEvent.store(true);
        }
      }
    }

    if (lastStableState && !longPressFired && !requireReleaseBeforePress && (now - pressStartMs >= longPressMs)) {
      longPressFired = true;
      longPressEvent.store(true);
      if (cancelArmed.load()) {
        cancelRequested.store(true);
        if (boardDriver != nullptr)
          boardDriver->setOledBodyText("cencelling...");
      }
    }

    vTaskDelay(pdMS_TO_TICKS(pollMs));
  }
}
