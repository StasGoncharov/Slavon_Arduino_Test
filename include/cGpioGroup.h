#ifndef CGPIOGROUP_H
#define CGPIOGROUP_H

#include <Arduino.h>
#include "IGpioOutput.h"

static constexpr uint8_t KGPIOGROUPSIZE = 8;

class cGpioGroup {
public:
  cGpioGroup(const uint8_t (&pins)[KGPIOGROUPSIZE], bool initialValue);
  ~cGpioGroup();

  void setAll(bool value);
  void on(uint8_t index);
  void off(uint8_t index);
  bool state(uint8_t index) const;

private:
  IGpioOutput* gpioOutputs[KGPIOGROUPSIZE];
};

#endif
