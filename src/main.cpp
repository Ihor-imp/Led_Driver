#include <Arduino.h>
#include "led.h"

Led led(12);

void setup()
{
    Serial.begin(9600);

    led.begin();

    led.setBrightness(0);
    Serial.println(led.isOff());

    led.setBrightness(100);
    Serial.println(led.isOn());

    led.increaseBrightness(50);
    Serial.println(led.isOn());
}

void loop()
{
}