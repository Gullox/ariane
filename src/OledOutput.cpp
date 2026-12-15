#include "../include/outputs/OledOutput.h"

OledOutput::OledOutput(DisplayService &display)
    : display(display)
{
}

void OledOutput::begin()
{
    display.begin();
}

bool OledOutput::send(const SensorData &data)
{
    if (!display.isReady())
    {
        return false;
    }

    display.showObservation(data);
    return true;
}

String OledOutput::getName() const
{
    return "OledOutput";
}