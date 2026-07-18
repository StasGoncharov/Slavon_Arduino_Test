#ifndef CSH1106_H
#define CSH1106_H

#include <Arduino.h>
#include <Wire.h>

class CSH1106 {
public:
  // width: visible width (commonly 128), height: 64
  CSH1106(TwoWire &wire, uint8_t address = 0x3C, uint8_t width = 128, uint8_t height = 64, uint8_t colOffset = 2);

  // Initialize the display (call in setup)
  bool begin();

  // Clear framebuffer
  void clear();

  // Set or clear a pixel in framebuffer
  void setPixel(uint8_t x, uint8_t y, bool on);

  // Push framebuffer to display
  void update();

private:
  TwoWire &wire;
  uint8_t address;
  uint8_t width;
  uint8_t height;
  uint8_t colOffset;
  uint16_t pages;
  uint8_t *buffer;

  void writeCommand(uint8_t cmd);
  void writeData(const uint8_t *data, size_t len);
};

#endif
