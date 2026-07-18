#include "cDS18B20.h"

CDS18B20::CDS18B20(COneWire &oneWire) : ow(oneWire) {}

float CDS18B20::readTemperatureC() {
  // Start conversion
  if (!ow.reset()) return NAN;
  ow.writeByte(CMD_SKIP_ROM);
  ow.writeByte(CMD_CONVERT_T);

  // Wait for conversion: DS18B20 max 750ms for 12-bit
  delay(750);

  // Read scratchpad
  if (!ow.reset()) return NAN;
  ow.writeByte(CMD_SKIP_ROM);
  ow.writeByte(CMD_READ_SCRATCHPAD);

  uint8_t data[9];
  for (uint8_t i = 0; i < 9; ++i) data[i] = ow.readByte();

  int16_t raw = (int16_t)((data[1] << 8) | data[0]);
  float temp = (float)raw * 0.0625f;
  return temp;
}
