#include <Arduino.h>
#include "cTest.h"

// put function declarations here:
int myFunction(int, int);

cTest testObject;

void setup()
{
  // put your setup code here, to run once:
  int result = myFunction(2, 3);

  pinMode(LED_BUILTIN, OUTPUT); // Настройка пина встроенного светодиода

  testObject.write(result);
  Serial.begin(115200);
  Serial.println(testObject.read());
}

void loop() 
{
  // put your main code here, to run repeatedly:
  testObject.read();

  digitalWrite(LED_BUILTIN, HIGH); // Включить светодиод
  delay(1000);                     // Ждать 1 секунду
  digitalWrite(LED_BUILTIN, LOW);  // Выключить светодиод
  delay(1000);                     // Ждать 1 секунду
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}