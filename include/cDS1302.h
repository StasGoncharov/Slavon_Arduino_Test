#ifndef CDS1302_H
#define CDS1302_H

#include <Arduino.h>

struct DS1302_Time {
  uint8_t second; // 0-59
  uint8_t minute; // 0-59
  uint8_t hour;   // 0-23
  uint8_t day;    // 1-31
  uint8_t month;  // 1-12
  uint8_t year;   // 0-99
  uint8_t weekday; // 1-7 (optional)
};

class CDS1302 {
public:
  CDS1302(uint8_t cePin, uint8_t sclkPin, uint8_t ioPin);

  // Call once to configure pins
  void begin();

  // Read current time from RTC
  DS1302_Time readTime();

  // Set time to RTC
  void setTime(const DS1302_Time &t);

private:
  uint8_t ce;
  uint8_t sclk;
  uint8_t io;

  void ceHigh();
  void ceLow();
  void clockHigh();
  void clockLow();

  void writeByte(uint8_t b);
  uint8_t readByte();

  void writeRegister(uint8_t reg, uint8_t value);
  uint8_t readRegister(uint8_t reg);

  static uint8_t bcdToDec(uint8_t val);
  static uint8_t decToBcd(uint8_t val);
};

#endif
