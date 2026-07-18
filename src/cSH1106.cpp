#include "cSH1106.h"

CSH1106::CSH1106(TwoWire &wire, uint8_t address, uint8_t width, uint8_t height, uint8_t colOffset)
    : wire(wire), address(address), width(width), height(height), colOffset(colOffset) {
  pages = height / 8;
  buffer = (uint8_t *)malloc((size_t)width * pages);
  if (buffer) memset(buffer, 0, (size_t)width * pages);
}

bool CSH1106::begin() {
  wire.begin();
  // Basic init sequence for SH1106 (may be sufficient for many modules)
  writeCommand(0xAE); // display off
  writeCommand(0xD5); writeCommand(0x80); // clock divide
  writeCommand(0xA8); writeCommand(height - 1); // multiplex
  writeCommand(0xD3); writeCommand(0x00); // display offset
  writeCommand(0x40); // start line 0
  writeCommand(0xAD); writeCommand(0x8B); // DC-DC on (may vary by module)
  writeCommand(0xA1); // segment remap
  writeCommand(0xC8); // COM scan dec
  writeCommand(0xDA); writeCommand(0x12); // COM pins
  writeCommand(0x81); writeCommand(0x7F); // contrast
  writeCommand(0xD9); writeCommand(0x22); // pre-charge
  writeCommand(0xDB); writeCommand(0x35); // VCOM detect
  writeCommand(0xA4); // display all on resume
  writeCommand(0xA6); // normal display
  writeCommand(0xAF); // display on

  clear();
  update();
  return true;
}

void CSH1106::clear() {
  if (!buffer) return;
  memset(buffer, 0, (size_t)width * pages);
}

void CSH1106::setPixel(uint8_t x, uint8_t y, bool on) {
  if (!buffer) return;
  if (x >= width || y >= height) return;
  uint16_t idx = (y / 8) * width + x;
  uint8_t bit = 1 << (y & 7);
  if (on) buffer[idx] |= bit;
  else buffer[idx] &= ~bit;
}

void CSH1106::update() {
  if (!buffer) return;
  for (uint8_t page = 0; page < pages; ++page) {
    writeCommand(0xB0 | page); // set page
    uint8_t col = colOffset & 0x0FF;
    writeCommand(0x00 | (col & 0x0F)); // lower column
    writeCommand(0x10 | ((col >> 4) & 0x0F)); // higher column

    // Send width bytes for this page
    writeData(&buffer[page * width], width);
  }
}

void CSH1106::writeCommand(uint8_t cmd) {
  wire.beginTransmission(address);
  wire.write(0x00); // control byte: Co = 0, D/C# = 0 -> command
  wire.write(cmd);
  wire.endTransmission();
}

void CSH1106::writeData(const uint8_t *data, size_t len) {
  const size_t chunk = 16; // send in small chunks
  size_t sent = 0;
  while (sent < len) {
    size_t toSend = (len - sent) > chunk ? chunk : (len - sent);
    wire.beginTransmission(address);
    wire.write(0x40); // control byte: Co = 0, D/C# = 1 -> data
    for (size_t i = 0; i < toSend; ++i) wire.write(data[sent + i]);
    wire.endTransmission();
    sent += toSend;
  }
}
