/**
 * @file main.cpp
 * @brief Point d'entrée de l'application Ariane — Itération 6.
 *
 * @details
 * Cette version introduit la gestion explicite de l'état du système.
 *
 * Les observations provenant du capteur DHT22 sont acquises et validées
 * comme dans les itérations précédentes. Elles sont maintenant également
 * analysées afin de déterminer l'état courant du système.
 *
 * La classe SystemStateService centralise cette responsabilité et permet
 * au système de fonctionner selon quatre états :
 *
 * - ACTIF    : fonctionnement normal;
 * - ALERTE   : une condition nécessite une surveillance accrue;
 * - CRITIQUE : une condition critique a été détectée;
 * - ERREUR   : une donnée invalide ou incohérente a été détectée.
 *
 * Architecture de cette version :
 *
 *                    DhtInput
 *                       |
 *                       v
 *                  Application
 *                       |
 *                       v
 *                 DataValidator
 *                       |
 *              +--------+--------+
 *              |                 |
 *           valide            invalide
 *              |                 |
 *              v                 v
 *      SystemStateService      ERREUR
 *              |
 *              v
 *         SystemState
 *              |
 *       +------+-------+----------+
 *       |              |          |
 *     ACTIF          ALERTE    CRITIQUE
 *       |
 *       v
 *   Diffusion des observations
 *       |
 *       +--> SerialOutput
 *       |
 *       +--> OledOutput
 *
 * Les tâches périodiques introduites précédemment demeurent actives :
 *
 * - acquisition périodique du DHT22;
 * - diagnostic périodique du système;
 * - clignotement de la DEL d'état.
 *
 * Le diagnostic affiche maintenant également l'état courant du système.
 *
 * Le fichier main.cpp agit comme point de composition de l'application.
 * Il est responsable uniquement :
 * - de créer les composants principaux;
 * - de configurer les sources de données;
 * - de créer les destinations de sortie;
 * - d'établir les dépendances entre les composants;
 * - d'initialiser l'application;
 * - d'exécuter régulièrement les méthodes update().
 *
 * La détermination de l'état ne doit pas être réalisée dans main.cpp.
 * Cette responsabilité appartient à SystemStateService afin de conserver
 * une séparation claire entre l'orchestration, la validation des données
 * et la logique d'état du système.
 *
 * @par Établissement
 * Cégep de Rivière-du-Loup
 *
 * @par Programme
 * Techniques de l'informatique
 *
 * @par Cours
 * Objets connectés - A26
 *
 * @par Projet
 * Ariane — Itération 6
 *
 * @par Concepts introduits
 * - Gestion de l'état d'un système IoT
 * - Machine à états simple
 * - Énumération fortement typée avec enum class
 * - Centralisation de la logique d'état
 * - Transition entre différents états de fonctionnement
 * - Séparation entre validation des données et interprétation métier
 *
 * @par États du système
 * Les états sont définis à l'aide de l'énumération SystemState :
 *
 *   enum class SystemState
 *   {
 *       ACTIF,
 *       ALERTE,
 *       CRITIQUE,
 *       ERREUR
 *   };
 *
 * Signification des états :
 *
 * - ACTIF :
 *   le système fonctionne normalement et les valeurs observées se situent
 *   dans les limites prévues.
 *
 * - ALERTE :
 *   une valeur dépasse le seuil normal et nécessite une attention
 *   particulière, sans toutefois atteindre le niveau critique.
 *
 * - CRITIQUE :
 *   une valeur atteint ou dépasse un seuil critique nécessitant une
 *   intervention ou une réaction du système.
 *
 * - ERREUR :
 *   une observation invalide ou incohérente a été détectée.
 *
 * @par SystemStateService
 * Le service SystemStateService est responsable :
 *
 * - de conserver l'état courant du système;
 * - d'analyser les observations reçues;
 * - de déterminer les transitions d'état;
 * - de placer le système dans l'état approprié;
 * - de fournir l'état courant;
 * - de fournir le nom de l'état sous forme de texte pour l'affichage
 *   et le diagnostic.
 *
 * Les autres composants ne doivent pas reproduire les règles permettant
 * de déterminer l'état du système.
 *
 * @par Chaîne de traitement
 * Une observation suit maintenant le cheminement logique suivant :
 *
 *   Acquisition
 *       |
 *       v
 *   Validation
 *       |
 *       v
 *   Analyse de l'état
 *       |
 *       v
 *   Mise à jour de SystemState
 *       |
 *       v
 *   Diffusion / affichage / diagnostic
 *
 * La validation des données et la détermination de l'état constituent
 * deux responsabilités distinctes.
 *
 * DataValidator répond principalement à la question :
 *
 *   "Cette donnée est-elle valide et utilisable ?"
 *
 * SystemStateService répond plutôt à la question :
 *
 *   "Que signifie cette donnée pour l'état actuel du système ?"
 *
 * @par Règles de détermination de l'état
 * L'état du système est déterminé notamment à partir de l'humidité
 * mesurée par le capteur DHT22.
 *
 * Les seuils sont définis dans la configuration :
 *
 *   HUMIDITY_ALERT_THRESHOLD    = 60.0 %
 *   HUMIDITY_CRITICAL_THRESHOLD = 75.0 %
 *
 * Les règles utilisées sont :
 *
 * - humidité inférieure à 60 % :
 *     état ACTIF;
 *
 * - humidité supérieure ou égale à 60 % et inférieure à 75 % :
 *     état ALERTE;
 *
 * - humidité supérieure ou égale à 75 % :
 *     état CRITIQUE;
 *
 * - donnée invalide ou incohérente :
 *     état ERREUR.
 *
 * Les seuils sont centralisés dans la configuration afin d'éviter
 * l'utilisation de valeurs numériques dispersées dans le code et de
 * faciliter leur modification.
 *
 * @par Transitions d'état
 * L'état du système est réévalué lorsque de nouvelles observations
 * sont reçues.
 *
 * Un état n'est donc pas nécessairement permanent.
 *
 * Exemples de transitions possibles :
 *
 *   ACTIF --> ALERTE
 *   ACTIF --> CRITIQUE
 *   ACTIF --> ERREUR
 *   ALERTE --> ACTIF
 *   ALERTE --> CRITIQUE
 *   CRITIQUE --> ALERTE
 *   CRITIQUE --> ACTIF
 *   ERREUR --> ACTIF
 *
 * Le système doit pouvoir revenir vers un état normal lorsque les
 * données redeviennent valides et respectent les conditions prévues.
 *
 * @par Diagnostic
 * Le diagnostic périodique du système doit maintenant afficher au minimum :
 *
 * - l'état général du système;
 * - le nom de l'état courant;
 * - le nombre d'entrées enregistrées;
 * - le nombre de sorties enregistrées.
 *
 * Exemple :
 *
 *   [Ariane] Systeme actif
 *   [Ariane] Etat: ACTIF
 *   [Ariane] Entrees: 1
 *   [Ariane] Sorties: 2
 *
 * @par Tests de validation
 * Les comportements suivants doivent être vérifiés :
 *
 * - Humidité = 45 %   --> ACTIF
 * - Humidité = 59 %   --> ACTIF
 * - Humidité = 60 %   --> ALERTE
 * - Humidité = 65 %   --> ALERTE
 * - Humidité = 74 %   --> ALERTE
 * - Humidité = 75 %   --> CRITIQUE
 * - Humidité = 80 %   --> CRITIQUE
 * - Humidité = -10 %  --> ERREUR
 * - Température = NaN --> ERREUR
 * - Après ERREUR, humidité = 40 % --> ACTIF
 *
 * Les valeurs situées exactement aux limites des seuils doivent être
 * testées afin de vérifier correctement les conditions de transition.
 *
 * @par Plateforme
 * - Microcontrôleur : ESP32
 * - Capteur          : DHT22
 * - Affichage        : écran OLED
 * - Framework        : Arduino
 * - Environnement    : PlatformIO
 * - Langage          : C++
 *
 * @par Composants
 * - Application        : orchestre l'acquisition, la validation,
 *                        l'analyse et la diffusion des observations.
 * - DhtInput           : acquiert les mesures physiques du DHT22.
 * - DataValidator      : vérifie la validité des observations.
 * - SystemStateService : détermine et conserve l'état courant du système.
 * - SerialOutput       : transmet les observations et informations
 *                        vers le port série.
 * - OledOutput         : affiche localement les informations pertinentes.
 * - DisplayService     : encapsule l'accès matériel à l'écran OLED.
 * - StatusLedTask      : gère le clignotement périodique de la DEL d'état.
 *
 * @par Contraintes d'exécution
 * La méthode loop() doit demeurer non bloquante.
 *
 * Les méthodes update() doivent s'exécuter rapidement et retourner
 * le contrôle à la boucle principale.
 *
 * Aucun delay() ne doit être utilisé pour gérer les tâches périodiques,
 * les transitions d'état ou l'affichage.
 *
 * La détermination de l'état doit être effectuée à partir des données
 * disponibles sans bloquer l'exécution des autres composants.
 *
 * @par Évolutivité
 * La centralisation de l'état dans SystemStateService permettra aux
 * prochaines itérations d'adapter le comportement du système en fonction
 * de son état.
 *
 * Les sorties locales, les communications réseau et les futurs actionneurs
 * pourront notamment utiliser SystemState sans devoir recalculer eux-mêmes
 * les règles ayant conduit à cet état.
 *
 * @note
 * Cette itération introduit une distinction importante entre la validité
 * d'une observation et l'état opérationnel du système.
 *
 * Une donnée peut être parfaitement valide tout en représentant une
 * situation critique. Par exemple, une humidité de 80 % constitue une
 * mesure valide, mais place Ariane dans l'état CRITIQUE.
 *
 * @author Alain Dubé
 * @version 0.6.1
 * @date 2026-08-21
 */

#include <Arduino.h>

#include "../include/config/Config.h"
#include "../include/core/Application.h"
#include "../include/inputs/DhtInput.h"
#include "../include/inputs/ButtonInput.h"
#include "../include/outputs/MqttOutput.h"
#include "../include/outputs/SerialOutput.h"
#include "../include/outputs/OledOutput.h"
#include "../include/services/DisplayService.h"
#include "../include/services/SystemStateService.h"
#include "../include/services/WifiService.h"
#include "../include/tasks/StatusLedTask.h"

void mqttCallback(char *topic, byte *payload, unsigned int length);

SystemStateService stateService(
    HUMIDITY_ALERT_THRESHOLD,
    HUMIDITY_CRITICAL_THRESHOLD);

Application app(
    DIAGNOSTIC_INTERVAL_MS,
    stateService);

DhtInput dhtInput(
    "dht22",
    DHT_PIN,
    DHT_TYPE,
    DHT_INTERVAL_MS);

ButtonInput buttonInput(
    BUTTON_1_PIN,
    BUTTON_2_PIN,
    BUTTON_DEBOUNCE_MS);

SerialOutput serialOutput;
DisplayService displayService;
OledOutput oledOutput(displayService);
MqttOutput mqttOutput(stateService);
WifiService wifiService(
    WIFI_SSID,
    WIFI_PASSWORD,
    WIFI_RECONNECT_INTERVAL_MS);

StatusLedTask statusLed(
    STATUS_LED_PIN,
    STATUS_LED_INTERVAL_MS);

bool parseDisplayValue(const String &json, int &value)
{
    String message = json;
    message.trim();

    if (!message.startsWith("{") || !message.endsWith("}"))
    {
        return false;
    }

    const String key = "\"display_value\"";
    int keyIndex = message.indexOf(key);
    if (keyIndex < 0)
    {
        return false;
    }

    int colonIndex = message.indexOf(':', keyIndex + key.length());
    if (colonIndex < 0)
    {
        return false;
    }

    String numberText = message.substring(colonIndex + 1);
    numberText.trim();

    int separator = numberText.indexOf(',');
    if (separator < 0)
    {
        separator = numberText.length() - 1;
    }

    String integerText = numberText.substring(0, separator);
    integerText.trim();

    if (integerText.length() == 0)
    {
        return false;
    }

    bool negative = integerText.charAt(0) == '-';
    int digitStart = negative ? 1 : 0;
    if (digitStart == integerText.length())
    {
        return false;
    }

    for (int i = digitStart; i < integerText.length(); ++i)
    {
        if (!isDigit(integerText.charAt(i)))
        {
            return false;
        }
    }

    value = integerText.toInt();
    return value >= 0 && value <= 100;
}

bool isBipCommand(String command)
{
    command.trim();
    if (command == "bip")
    {
        return true;
    }

    const int actionKey = command.indexOf("\"action\"");
    if (actionKey < 0)
    {
        return false;
    }

    const int colon = command.indexOf(':', actionKey);
    const int valueStart = command.indexOf('"', colon + 1);
    if (colon < 0 || valueStart < 0)
    {
        return false;
    }

    const int valueEnd = command.indexOf('"', valueStart + 1);
    return valueEnd > valueStart &&
           command.substring(valueStart + 1, valueEnd) == "bip";
}

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    String message;
    message.reserve(length);

    for (unsigned int i = 0; i < length; ++i)
    {
        message += static_cast<char>(payload[i]);
    }

    Serial.print("[MQTT] Recu sur ");
    Serial.print(topic);
    Serial.print(" : ");
    Serial.println(message);

    if (strcmp(topic, MQTT_TOPIC_DISPLAY) == 0)
    {
        int displayValue = 0;
        if (parseDisplayValue(message, displayValue))
        {
            displayService.setGrafanaValue(displayValue);
            Serial.print("[OLED] Nouvelle valeur Grafana: ");
            Serial.println(displayValue);
        }
        else
        {
            Serial.println("[OLED] Message display_value invalide: ignore");
        }
        return;
    }

    if (isBipCommand(message))
    {
        tone(BUZZER_PIN, 2000, 180);
        mqttOutput.publishAck("{\"action\":\"bip\",\"success\":true}");
        return;
    }

    mqttOutput.publishAck("{\"success\":false,\"error\":\"commande inconnue\"}");
}

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);
    pinMode(BUZZER_PIN, OUTPUT);
    noTone(BUZZER_PIN);

    app.addInput(&dhtInput);
    app.addInput(&buttonInput);
    app.addOutput(&serialOutput);
    app.addOutput(&oledOutput);
    app.addOutput(&mqttOutput);

    wifiService.begin();
    mqttOutput.begin(mqttCallback);
    app.begin();
    statusLed.begin();

    Serial.println("Ariane V6 - Etats du systeme");
}

void loop()
{
    wifiService.update();
    mqttOutput.update();
    app.update();
    statusLed.update();
}