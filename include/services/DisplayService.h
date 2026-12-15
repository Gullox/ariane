#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "../models/SensorData.h"

class DisplayService
{
private:
    Adafruit_SSD1306 display;
    bool ready;

    bool hasObservation;
    String observationSource;
    String observationType;
    float observationValue;
    String observationUnit;

    bool hasGrafanaValue;
    String grafanaValue;

    void redraw();

public:
    DisplayService();

    void begin();
    bool isReady() const;

    void showMessage(const String &line1, const String &line2);
    void showObservation(const SensorData &data);
    void setGrafanaValue(String value);
};