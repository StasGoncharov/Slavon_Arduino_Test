#include "cTest.h"

cTest::cTest() : cValue(0) {
}

int cTest::read() const {
  return cValue;
}

void cTest::write(int value) {
  cValue = value;
}
