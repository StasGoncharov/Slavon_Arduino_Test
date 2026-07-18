#ifndef IGPIOOUTPUT_H
#define IGPIOOUTPUT_H

#include <Arduino.h>

class IGpioOutput {
public:
  IGpioOutput(uint8_t pin, bool initialValue);

  void on();
  void off();
  bool state() const;

private:
  void setValue(bool value);

  uint8_t pinNumber;
  bool currentState;
};

#endif
