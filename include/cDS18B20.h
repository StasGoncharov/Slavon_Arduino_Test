#ifndef CDS18B20_H
#define CDS18B20_H

#include <Arduino.h>
#include "cOneWire.h"

class CDS18B20 {
public:
  // Use an existing OneWire bus instance (shared bus)
  explicit CDS18B20(COneWire &oneWire);

  // Read temperature in Celsius. Returns NAN on error.
  float readTemperatureC();

private:
  COneWire &ow;
  static const uint8_t CMD_CONVERT_T = 0x44;
  static const uint8_t CMD_READ_SCRATCHPAD = 0xBE;
  static const uint8_t CMD_SKIP_ROM = 0xCC;
};

#endif
