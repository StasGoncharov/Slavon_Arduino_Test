#include <Arduino.h>
#include "cTest.h"

// put function declarations here:
int myFunction(int, int);

cTest testObject;

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
  testObject.write(result);
  Serial.begin(115200);
  Serial.println(testObject.read());
  testObject.write(10);
}

void loop() {
  // put your main code here, to run repeatedly:
   testObject.read();
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}