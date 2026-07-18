#include "cGpioGroup.h"

cGpioGroup::cGpioGroup(const uint8_t (&pins)[KGPIOGROUPSIZE], bool initialValue) {
  for (uint8_t i = 0; i < KGPIOGROUPSIZE; ++i) {
    gpioOutputs[i] = new IGpioOutput(pins[i], initialValue);
  }
}

cGpioGroup::~cGpioGroup() {
  for (uint8_t i = 0; i < KGPIOGROUPSIZE; ++i) {
    delete gpioOutputs[i];
  }
}

void cGpioGroup::setAll(bool value) {
  for (uint8_t i = 0; i < KGPIOGROUPSIZE; ++i) {
    if (gpioOutputs[i] != nullptr) {
      if (value) {
        gpioOutputs[i]->on();
      } else {
        gpioOutputs[i]->off();
      }
    }
  }
}

void cGpioGroup::on(uint8_t index) {
  if (index < KGPIOGROUPSIZE && gpioOutputs[index] != nullptr) {
    gpioOutputs[index]->on();
  }
}

void cGpioGroup::off(uint8_t index) {
  if (index < KGPIOGROUPSIZE && gpioOutputs[index] != nullptr) {
    gpioOutputs[index]->off();
  }
}

bool cGpioGroup::state(uint8_t index) const {
  if (index < KGPIOGROUPSIZE && gpioOutputs[index] != nullptr) {
    return gpioOutputs[index]->state();
  }
  return false;
}
