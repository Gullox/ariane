#include "../include/services/WifiService.h"

#include <Arduino.h>
#include <WiFi.h>

WifiService::WifiService(
    const char *ssid,
    const char *password,
    unsigned long reconnectIntervalMs)
    : ssid(ssid),
      password(password),
      lastAttemptMs(0),
      reconnectIntervalMs(reconnectIntervalMs)
{
}

void WifiService::begin()
{
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    WiFi.begin(ssid, password);
    lastAttemptMs = millis();
}

void WifiService::update()
{
    if (WiFi.status() == WL_CONNECTED ||
        millis() - lastAttemptMs < reconnectIntervalMs)
    {
        return;
    }

    Serial.println("[WiFi] Reconnexion en cours...");
    WiFi.reconnect();
    lastAttemptMs = millis();
}
