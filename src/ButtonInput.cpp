#include "../include/inputs/ButtonInput.h"

ButtonInput::ButtonInput(
    uint8_t button1Pin,
    uint8_t button2Pin,

    unsigned long debounceMs)
    : button1Pin(button1Pin),
      button2Pin(button2Pin),
      debounceMs(debounceMs),
      lastEventMs(0),
      button1Previous(HIGH),
      button2Previous(HIGH),
      detectedButton(0)
{
}

void ButtonInput::begin()
{
    pinMode(button1Pin, INPUT_PULLUP);
    pinMode(button2Pin, INPUT_PULLUP);
    count = 0;
    button1Previous = digitalRead(button1Pin);
    button2Previous = digitalRead(button2Pin);
}

bool ButtonInput::available()
{
    bool button1Current = digitalRead(button1Pin);
    bool button2Current = digitalRead(button2Pin);

    unsigned long now = millis();
    unsigned long countTime = millis();

    if (now - lastEventMs >= debounceMs)
    {
        if (button1Previous == HIGH && button1Current == LOW)
        {
            detectedButton = 1;
            lastEventMs = now;

            count++;
        }
        else if (button2Previous == HIGH && button2Current == LOW)
        {
            detectedButton = 2;
            lastEventMs = now;
                        count++;

        }
        else
        {
            detectedButton = 0;
        }
    }
    if(countTime - lastEventMsCount >= 5000) {
        sentCount = count;
        count = 0;
        lastEventMsCount = countTime;
        return true;
    }

    button1Previous = button1Current;
    button2Previous = button2Current;

    return false;
}

SensorData ButtonInput::read()
{
    int button = detectedButton;
    detectedButton = 0;

    return SensorData(
        "buttons",
        "button",
        (float(sentCount) / 5), //moyenne
        String(sentCount),
        millis());
}

String ButtonInput::getName() const
{
    return "ButtonInput";
}
