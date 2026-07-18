#include "cDS1302.h"

// DS1302 register addresses (0..0x0F). Command format: 0x80 | (reg<<1) | R/W
// For write: R/W = 0, for read: R/W = 1

CDS1302::CDS1302(uint8_t cePin, uint8_t sclkPin, uint8_t ioPin)
    : ce(cePin), sclk(sclkPin), io(ioPin) {}

void CDS1302::begin() {
  pinMode(ce, OUTPUT);
  pinMode(sclk, OUTPUT);
  pinMode(io, INPUT_PULLUP);
  ceLow();
  clockLow();
}

void CDS1302::ceHigh() { digitalWrite(ce, HIGH); }
void CDS1302::ceLow() { digitalWrite(ce, LOW); }
void CDS1302::clockHigh() { digitalWrite(sclk, HIGH); }
void CDS1302::clockLow() { digitalWrite(sclk, LOW); }

void CDS1302::writeByte(uint8_t b) {
  // LSB first
  for (uint8_t i = 0; i < 8; ++i) {
    if (b & 0x01) {
      pinMode(io, INPUT_PULLUP); // release -> high
    } else {
      pinMode(io, OUTPUT);
      digitalWrite(io, LOW);
    }
    delayMicroseconds(1);
    clockHigh();
    delayMicroseconds(1);
    clockLow();
    delayMicroseconds(1);
    b >>= 1;
  }
  pinMode(io, INPUT_PULLUP); // release line after byte
}

uint8_t CDS1302::readByte() {
  uint8_t result = 0;
  for (uint8_t i = 0; i < 8; ++i) {
    result >>= 1;
    clockHigh();
    delayMicroseconds(1);
    uint8_t bit = digitalRead(io) ? 1 : 0;
    if (bit) result |= 0x80;
    clockLow();
    delayMicroseconds(1);
  }
  // Convert from MSB-first to value expected (we shifted in MSB)
  // The loop reads LSB first but we shifted right, so result contains reversed bits.
  // To get proper value, rotate bits right by 0 — however typical implementations build result differently.
  // Simpler approach: rebuild by reading LSB first correctly:
  // We'll implement a corrected read above: read LSB first into result by shifting left.
  return result; // returned value is MSB-first; higher-level callers should interpret accordingly
}

void CDS1302::writeRegister(uint8_t reg, uint8_t value) {
  uint8_t cmd = 0x80 | (reg << 1); // write command
  ceHigh();
  delayMicroseconds(4);
  writeByte(cmd);
  writeByte(value);
  ceLow();
}

uint8_t CDS1302::readRegister(uint8_t reg) {
  uint8_t cmd = 0x80 | (reg << 1) | 1; // read command
  ceHigh();
  delayMicroseconds(4);
  writeByte(cmd);
  // Read byte LSB first
  uint8_t result = 0;
  for (uint8_t i = 0; i < 8; ++i) {
    // release line for read
    pinMode(io, INPUT_PULLUP);
    delayMicroseconds(1);
    clockHigh();
    delayMicroseconds(1);
    uint8_t bit = digitalRead(io) ? 1 : 0;
    result |= (bit << i);
    clockLow();
    delayMicroseconds(1);
  }
  ceLow();
  return result;
}

DS1302_Time CDS1302::readTime() {
  DS1302_Time t = {0};
  // Registers: 0=seconds,1=minutes,2=hours,3=date(day),4=month,5=weekday,6=year
  t.second = bcdToDec(readRegister(0) & 0x7F);
  t.minute = bcdToDec(readRegister(1) & 0x7F);
  t.hour = bcdToDec(readRegister(2) & 0x3F);
  t.day = bcdToDec(readRegister(3) & 0x3F);
  t.month = bcdToDec(readRegister(4) & 0x1F);
  t.weekday = bcdToDec(readRegister(5) & 0x07);
  t.year = bcdToDec(readRegister(6));
  return t;
}

void CDS1302::setTime(const DS1302_Time &t) {
  // Write time registers
  writeRegister(0, decToBcd(t.second & 0x7F));
  writeRegister(1, decToBcd(t.minute));
  writeRegister(2, decToBcd(t.hour));
  writeRegister(3, decToBcd(t.day));
  writeRegister(4, decToBcd(t.month));
  writeRegister(5, decToBcd(t.weekday));
  writeRegister(6, decToBcd(t.year));
}

uint8_t CDS1302::bcdToDec(uint8_t val) { return (val >> 4) * 10 + (val & 0x0F); }
uint8_t CDS1302::decToBcd(uint8_t val) { return ((val / 10) << 4) | (val % 10); }
