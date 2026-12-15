#include "../include/services/MqttService.h"

#include "../include/config/Config.h"

#include <WiFi.h>

MqttService::MqttService(
    const char *host,
    uint16_t port,
    const char *clientId,
    const char *commandTopic,
    const char *displayTopic,
    unsigned long retryIntervalMs)
    : mqttClient(wifiClient),
      host(host),
      port(port),
      clientId(clientId),
      commandTopic(commandTopic),
      displayTopic(displayTopic),
      retryIntervalMs(retryIntervalMs),
      lastAttemptMs(0)
{
}

void MqttService::begin(MqttCallback callback)
{
    mqttClient.setServer(host, port);
    mqttClient.setCallback(callback);
    lastAttemptMs = millis() - retryIntervalMs;
}

bool MqttService::connectAndSubscribe()
{
    if (!mqttClient.connect(clientId, MQTT_USERNAME, MQTT_PASSWORD))
    {
        Serial.print("[MQTT] Connexion echouee, state=");
        Serial.println(mqttClient.state());
        return false;
    }

    if (!mqttClient.subscribe(commandTopic) || !mqttClient.subscribe(displayTopic))
    {
        Serial.println("[MQTT] Echec de l'abonnement a une commande MQTT.");
        mqttClient.disconnect();
        return false;
    }

    Serial.print("[MQTT] Abonne a : ");
    Serial.println(commandTopic);
    Serial.print("[MQTT] Abonne a : ");
    Serial.println(displayTopic);
    return true;
}

void MqttService::update()
{
    if (mqttClient.connected())
    {
        mqttClient.loop();
        return;
    }

    if (WiFi.status() != WL_CONNECTED ||
        millis() - lastAttemptMs < retryIntervalMs)
    {
        return;
    }

    lastAttemptMs = millis();
    connectAndSubscribe();
}

bool MqttService::publish(const char *topic, const String &payload)
{
    return mqttClient.connected() &&
           mqttClient.publish(topic, payload.c_str());
}

bool MqttService::isConnected() const
{
    return const_cast<MqttService *>(this)->mqttClient.connected();
}
