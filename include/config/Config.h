#pragma once

#define SERIAL_BAUD_RATE 115200

#define DHT_PIN 27
#define DHT_TYPE DHT22

#define DHT_INTERVAL_MS 2000

#define TEMPS_MIN -40
#define TEMPS_MAX 80
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

#define STATUS_LED_PIN 2

#define STATUS_LED_INTERVAL_MS 500
#define DIAGNOSTIC_INTERVAL_MS 10000

#define BUZZER_PIN 17

#define BUTTON_1_PIN 35
#define BUTTON_2_PIN 39
#define BUTTON_DEBOUNCE_MS 250

#define WIFI_SSID "EcoleDuWeb2.4g"
#define WIFI_PASSWORD "EcoleDuWEB@@"
#define WIFI_RECONNECT_INTERVAL_MS 5000

#define MQTT_HOST "smartaccess.florient.dev"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ariane-i6"
#define MQTT_RETRY_INTERVAL_MS 5000
#define MQTT_USERNAME "esp32"
#define MQTT_PASSWORD "le_Mot_de_passe_tr0p_Secure"
#define MQTT_TOPIC_OBSERVATIONS "ariane/i6/observations"
#define MQTT_TOPIC_COMMANDS "ariane/i6/commands"
#define MQTT_TOPIC_ACKS "ariane/i6/acks"
#define MQTT_TOPIC_BUTTONS "ariane/i6/buttons"
#define MQTT_TOPIC_DISPLAY "ariane/i6/display"

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDRESS 0x3C

#define HUMIDITY_ALERT_THRESHOLD 60.0
#define HUMIDITY_CRITICAL_THRESHOLD 75.0