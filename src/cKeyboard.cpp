#include "cKeyboard.h"

CKeyboard::CKeyboard(uint8_t pin0, uint8_t pin1, uint8_t pin2, uint8_t pin3) {
  pins[0] = pin0;
  pins[1] = pin1;
  pins[2] = pin2;
  pins[3] = pin3;

  for (uint8_t i = 0; i < BUTTON_COUNT; ++i) {
    pinMode(pins[i], INPUT);
    lastReading[i] = 0;
    stableCount[i] = STABLE_REQUIRED; // treat initial reading as already stable
    buttonState[i] = false;
  }
}

void CKeyboard::run() {
  for (uint8_t i = 0; i < BUTTON_COUNT; ++i) {
    uint8_t val = digitalRead(pins[i]) ? 1 : 0;

    if (val == lastReading[i]) {
      if (stableCount[i] < 255) ++stableCount[i];
      if (stableCount[i] >= STABLE_REQUIRED) {
        bool pressed = (val == 1);
        if (buttonState[i] != pressed) {
          buttonState[i] = pressed;
        }
      }
    } else {
      lastReading[i] = val;
      stableCount[i] = 1;
    }
  }
}

bool CKeyboard::isPressed(uint8_t index) const {
  if (index >= BUTTON_COUNT) return false;
  return buttonState[index];
}
