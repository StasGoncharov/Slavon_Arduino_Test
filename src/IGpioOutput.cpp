#include "IGpioOutput.h"

IGpioOutput::IGpioOutput(uint8_t pin, bool initialValue)
    : pinNumber(pin), currentState(false) {
  pinMode(pinNumber, OUTPUT);
  setValue(initialValue);
}

void IGpioOutput::on() {
  setValue(true);
}

void IGpioOutput::off() {
  setValue(false);
}

bool IGpioOutput::state() const {
  return currentState;
}

void IGpioOutput::setValue(bool value) {
  digitalWrite(pinNumber, value ? HIGH : LOW);
  currentState = value;
}
