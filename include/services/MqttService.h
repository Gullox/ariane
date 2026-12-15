#pragma once

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>

using MqttCallback = void (*)(char *topic, byte *payload, unsigned int length);

class MqttService
{
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    const char *host;
    uint16_t port;
    const char *clientId;
    const char *commandTopic;
    const char *displayTopic;
    unsigned long retryIntervalMs;
    unsigned long lastAttemptMs;

    bool connectAndSubscribe();

public:
    MqttService(
        const char *host,
        uint16_t port,
        const char *clientId,
        const char *commandTopic,
        const char *displayTopic,
        unsigned long retryIntervalMs);

    void begin(MqttCallback callback);
    void update();
    bool publish(const char *topic, const String &payload);
    bool isConnected() const;
};
