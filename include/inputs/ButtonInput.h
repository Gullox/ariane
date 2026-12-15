#pragma once

#include <Arduino.h>
#include "../interfaces/IInputSource.h"

class ButtonInput : public IInputSource
{
private:
    uint8_t button1Pin;
    uint8_t button2Pin;
    unsigned long debounceMs;
    unsigned long lastEventMs;
    bool button1Previous;
    bool button2Previous;
    int detectedButton;

public:
    ButtonInput(
        uint8_t button1Pin,
        uint8_t button2Pin,
        unsigned long debounceMs);

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;
};
