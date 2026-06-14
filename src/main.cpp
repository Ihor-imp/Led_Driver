#include "led.h"

Led led(12);

void setup()
{
  led.begin();
  Serial.begin(9600);
  led.blink(1000);
}

void loop()
{
  led.update();
}