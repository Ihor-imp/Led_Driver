#include <Arduino.h>
#include "Led.h"

Led led(12);
Led led1(11);

void setup()
{
  Serial.begin(9600);

  led.begin();
  led.increaseBrightness(130);
  led1.increaseBrightness(0);

  Serial.println(led.isOn());
  Serial.println(led1.isOn());
}

void loop()
{
}