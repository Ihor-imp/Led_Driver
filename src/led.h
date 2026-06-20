#pragma once
#include <Arduino.h>

enum class LedState
{
    On,
    Off
};

class Led
{
private:
    const uint8_t PIN;
    uint32_t blinkTime = 0;
    uint32_t timeMs = 0;
    uint8_t brightness = 0;

    bool blinking = false;

    LedState currentState = LedState::Off;
    LedState lastState = LedState::Off;

    void applyState(LedState state);
    void toggleState();

public:
    Led(uint8_t pin);

    void begin();
    void on();
    void off();
    void toggle();
    void update();

    void blink(uint32_t interval);
    void stopBlink();

    void setBrightness(uint8_t value);
    void increaseBrightness(uint8_t step);

    bool isOn();
    bool isOff();
    bool isBlink();
};