#include "../include/services/DisplayService.h"
#include "../include/config/Config.h"
#include <Wire.h>

#define ICON_BUTTON_WIDTH 16
#define ICON_BUTTON_HEIGHT 16

const unsigned char iconButton[] PROGMEM = {
    0x00, 0x00,
    0x1C, 0x38,
    0x22, 0x44,
    0x41, 0x82,
    0x41, 0x82,
    0x22, 0x44,
    0x1C, 0x38,
    0x00, 0x00,
    0x00, 0x00,
    0x1C, 0x38,
    0x22, 0x44,
    0x41, 0x82,
    0x41, 0x82,
    0x22, 0x44,
    0x1C, 0x38,
    0x00, 0x00};

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1),
      ready(false),
      hasObservation(false),
      observationSource(""),
      observationType(""),
      observationValue(0),
      observationUnit(""),
      hasGrafanaValue(false),
      grafanaValue(0)
{
}

void DisplayService::begin()
{
    ready = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

    if (!ready)
    {
        Serial.println("[OLED] Initialisation echouee.");
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Ariane V6");
    display.println("OLED pret");
    display.display();
}

bool DisplayService::isReady() const
{
    return ready;
}

void DisplayService::showMessage(const String &line1, const String &line2)
{
    if (!ready)
    {
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(line1);
    display.println(line2);
    display.display();
}

void DisplayService::showObservation(const SensorData &data)
{
    if (!ready)
    {
        return;
    }

    hasObservation = true;
    observationSource = data.getSource();
    observationType = data.getType();
    observationValue = data.getValue();
    observationUnit = data.getUnit();
    redraw();
}

void DisplayService::setGrafanaValue(int value)
{
    if (!ready)
    {
        return;
    }

    hasGrafanaValue = true;
    grafanaValue = value;
    redraw();
}

void DisplayService::redraw()
{
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    display.println("Ariane");

    if (hasObservation)
    {
        display.print(observationType);
        display.print(": ");
        display.print(observationValue);
        display.print(" ");
        display.println(observationUnit);
    }

    if (hasGrafanaValue)
    {
        display.print("Grafana: ");
        display.println(grafanaValue);
        display.drawBitmap(
            OLED_WIDTH - ICON_BUTTON_WIDTH,
            0,
            iconButton,
            ICON_BUTTON_WIDTH,
            ICON_BUTTON_HEIGHT,
            SSD1306_WHITE);
    }

    display.display();
}