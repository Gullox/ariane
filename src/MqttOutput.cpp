#include "../include/outputs/MqttOutput.h"

#include "../include/config/Config.h"

MqttOutput::MqttOutput(SystemStateService &stateService)
    : mqttService(
          MQTT_HOST,
          MQTT_PORT,
          MQTT_CLIENT_ID,
          MQTT_TOPIC_COMMANDS,
          MQTT_TOPIC_DISPLAY,
          MQTT_RETRY_INTERVAL_MS),
      stateService(stateService),
      topic(MQTT_TOPIC_OBSERVATIONS),
      temperature(0),
      humidity(0),
      temperatureTimestamp(0),
      humidityTimestamp(0),
      hasTemperature(false),
      hasHumidity(false)
{
}

void MqttOutput::begin()
{
}

void MqttOutput::begin(MqttCallback callback)
{
    mqttService.begin(callback);
}

void MqttOutput::update()
{
    mqttService.update();
}

bool MqttOutput::send(const SensorData &data)
{
    if (data.getType() == "button")
    {
        return publishButtonEvent(
            static_cast<int>(data.getValue()),
            data.getTimestamp());
    }

    if (data.getType() == "temperature")
    {
        temperature = data.getValue();
        temperatureTimestamp = data.getTimestamp();
        hasTemperature = true;
    }
    else if (data.getType() == "humidity")
    {
        humidity = data.getValue();
        humidityTimestamp = data.getTimestamp();
        hasHumidity = true;
    }

    if (!hasTemperature || !hasHumidity)
    {
        return false;
    }

    unsigned long timestamp = temperatureTimestamp > humidityTimestamp
                                  ? temperatureTimestamp
                                  : humidityTimestamp;

    String payload = "{\"device\":\"" MQTT_CLIENT_ID "\",\"source\":\"";
    payload += data.getSource();
    payload += "\",\"temperature\":";
    payload += String(temperature, 2);
    payload += ",\"temperatureUnit\":\"C\",\"humidity\":";
    payload += String(humidity, 2);
    payload += ",\"humidityUnit\":\"%\",\"timestamp\":";
    payload += String(timestamp);
    payload += ",\"state\":\"";
    payload += stateService.getStateName();
    payload += "\"}";

    return mqttService.publish(topic, payload);
}

bool MqttOutput::publishButtonEvent(int buttonNumber, unsigned long uptimeMs)
{
    if (buttonNumber != 1 && buttonNumber != 2)
    {
        return false;
    }

    String payload = "{\"device\":\"" MQTT_CLIENT_ID "\",\"button\":";
    payload += String(buttonNumber);
    payload += ",\"event\":\"pressed\",\"uptime_ms\":";
    payload += String(uptimeMs);
    payload += "}";

    return mqttService.publish(MQTT_TOPIC_BUTTONS, payload);
}

String MqttOutput::getName() const
{
    return "MQTT";
}

bool MqttOutput::publishAck(const String &ack)
{
    return mqttService.publish(MQTT_TOPIC_ACKS, ack);
}
