#ifndef CKEYBOARD_H
#define CKEYBOARD_H

#include <Arduino.h>

class CKeyboard {
public:
  CKeyboard(uint8_t pin0, uint8_t pin1, uint8_t pin2, uint8_t pin3);

  // Execute one step of the debouncing state machine. Call externally once per step.
  void run();

  // Returns true if button (0..3) is considered pressed, false otherwise.
  bool isPressed(uint8_t index) const;

private:
  static const uint8_t BUTTON_COUNT = 4;
  static const uint8_t STABLE_REQUIRED = 10;

  uint8_t pins[BUTTON_COUNT];
  uint8_t lastReading[BUTTON_COUNT];
  uint8_t stableCount[BUTTON_COUNT];
  bool buttonState[BUTTON_COUNT];
};

#endif
