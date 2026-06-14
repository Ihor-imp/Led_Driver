#include "led.h"

Led::Led(uint8_t PIN)
    : PIN(PIN)
{
}

void Led::begin()
{
    pinMode(PIN, OUTPUT);
}

void Led::on()
{
    if (blinking)
    {
        blinking = false;
    }
    applyState(LedState::On);
}

void Led::off()
{
    if (blinking)
    {
        blinking = false;
    }
    applyState(LedState::Off);
}

void Led::toggleState()
{
    if (currentState == LedState::Off)
        {
            applyState(LedState::On);
        }
        else
        {
            applyState(LedState::Off);
        }
}

void Led::toggle()
{
    if (blinking)
    {
        blinking = false;
       toggleState();
    }
    else
    {
       toggleState();
    }
}

void Led::blink(uint32_t interval)
{
    blinkTime = interval;
    blinking = true;
}

void Led::update()
{
    if (blinking)
    {
        if (millis() - timeMs >= blinkTime)
        {
            toggleState();
            timeMs = millis();
        }
    }
}

void Led::applyState(LedState state)
{
    currentState = state;
    if (state == LedState::Off)
    {
        digitalWrite(PIN, LOW);
    }
    else
    {
        digitalWrite(PIN, HIGH);
    }
}

bool Led::isOn()
{
    return currentState == LedState::On;
}
bool Led::isOff()
{
    return currentState == LedState::Off;
}