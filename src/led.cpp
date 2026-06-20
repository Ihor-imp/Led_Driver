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
        stopBlink();
    }
    applyState(LedState::On);
}

void Led::off()
{
    if (blinking)
    {
        stopBlink();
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
        stopBlink();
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

void Led::stopBlink()
{
    blinking = false;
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

void Led::setBrightness(uint8_t value)
{
    brightness = value;
    analogWrite(PIN, brightness);

    if (brightness > 0)
    {
        currentState = LedState::On;
    }
    else
    {
        currentState = LedState::Off;
    }
}

void Led::increaseBrightness(uint8_t step)
{
    if (brightness + step > 255)
    {
        setBrightness(255);
    }
    else
    {
        setBrightness(brightness + step);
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

bool Led::isBlink()
{
    return blinking;
}