#include "cOneWire.h"

COneWire::COneWire(uint8_t pin) : pin(pin) {
  pinMode(pin, INPUT_PULLUP);
}

void COneWire::driveLow() {
  digitalWrite(pin, LOW);
  pinMode(pin, OUTPUT);
}

void COneWire::release() {
  pinMode(pin, INPUT_PULLUP);
}

bool COneWire::reset() {
  // Reset pulse
  driveLow();
  delayMicroseconds(480);
  release();

  // Wait for presence
  delayMicroseconds(70);
  uint8_t presence = (digitalRead(pin) == LOW) ? 1 : 0;

  // Wait for end of timeslot
  delayMicroseconds(410);
  return presence != 0;
}

void COneWire::writeBit(uint8_t bit) {
  if (bit) {
    // Write 1
    driveLow();
    delayMicroseconds(6);
    release();
    delayMicroseconds(64);
  } else {
    // Write 0
    driveLow();
    delayMicroseconds(60);
    release();
    delayMicroseconds(10);
  }
}

uint8_t COneWire::readBit() {
  uint8_t bit;
  driveLow();
  delayMicroseconds(6);
  release();
  delayMicroseconds(9);
  bit = digitalRead(pin) ? 1 : 0;
  delayMicroseconds(55);
  return bit;
}

void COneWire::writeByte(uint8_t value) {
  for (uint8_t i = 0; i < 8; ++i) {
    writeBit(value & 0x01);
    value >>= 1;
  }
}

uint8_t COneWire::readByte() {
  uint8_t result = 0;
  for (uint8_t i = 0; i < 8; ++i) {
    uint8_t b = readBit();
    result |= (b << i);
  }
  return result;
}
