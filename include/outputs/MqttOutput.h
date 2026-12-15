#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../services/MqttService.h"
#include "../services/SystemStateService.h"

class MqttOutput : public IOutputTarget
{
private:
    MqttService mqttService;
    SystemStateService &stateService;
    const char *topic;

    float temperature;
    float humidity;
    unsigned long temperatureTimestamp;
    unsigned long humidityTimestamp;
    bool hasTemperature;
    bool hasHumidity;

public:
    explicit MqttOutput(SystemStateService &stateService);

    void begin() override;
    void begin(MqttCallback callback);
    void update();
    bool send(const SensorData &data) override;
    bool publishButtonEvent(String count, float averageCount, unsigned long uptimeMs);
    String getName() const override;
    bool publishAck(const String &ack);
};