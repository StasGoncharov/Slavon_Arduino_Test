#ifndef CONEONEWIRE_H
#define CONEONEWIRE_H

#include <Arduino.h>

class COneWire {
public:
  explicit COneWire(uint8_t pin);

  // Reset the 1-Wire bus and check for presence pulse. Returns true if a device is present.
  bool reset();

  // Write a single bit (0 or 1).
  void writeBit(uint8_t bit);

  // Read a single bit (returns 0 or 1).
  uint8_t readBit();

  // Write a byte (LSB first).
  void writeByte(uint8_t value);

  // Read a byte (LSB first).
  uint8_t readByte();

private:
  uint8_t pin;

  // Drive the bus low
  void driveLow();

  // Release the bus (enable pull-up)
  void release();
};

#endif
