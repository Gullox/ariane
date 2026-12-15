#include "../include/core/Application.h"
#include "../include/services/DataValidator.h"
#include <Arduino.h>

Application::Application(
    unsigned long diagnosticIntervalMs,
    SystemStateService &stateService)
    : inputCount(0),
      outputCount(0),
      lastDiagnosticMs(0),
      diagnosticIntervalMs(diagnosticIntervalMs),
      stateService(stateService)
{
    for (int i = 0; i < MAX_INPUTS; i++)
    {
        inputs[i] = nullptr;
    }

    for (int i = 0; i < MAX_OUTPUTS; i++)
    {
        outputs[i] = nullptr;
    }
}

void Application::addInput(IInputSource *input)
{
    if (inputCount < MAX_INPUTS)
    {
        inputs[inputCount++] = input;
    }
}

void Application::addOutput(IOutputTarget *output)
{
    if (outputCount < MAX_OUTPUTS)
    {
        outputs[outputCount++] = output;
    }
}

void Application::begin()
{
    Serial.println("Initialisation des entrees...");

    for (int i = 0; i < inputCount; i++)
    {
        Serial.print("- ");
        Serial.println(inputs[i]->getName());
        inputs[i]->begin();
    }

    Serial.println("Initialisation des sorties...");

    for (int i = 0; i < outputCount; i++)
    {
        Serial.print("- ");
        Serial.println(outputs[i]->getName());
        outputs[i]->begin();
    }
}

void Application::update()
{
    updateInputs();
    updateDiagnostic();
}

void Application::updateInputs()
{
    for (int i = 0; i < inputCount; i++)
    {
        if (inputs[i]->available())
        {
            SensorData data = inputs[i]->read();

            if (DataValidator::isValid(data))
            {
                stateService.updateFromData(data);

                for (int j = 0; j < outputCount; j++)
                {
                    outputs[j]->send(data);
                }
            }
            else
            {
                stateService.setError();
                Serial.println("[Ariane] Donnee invalide -> ERREUR");
            }
        }
    }
}

void Application::updateDiagnostic()
{
    if (millis() - lastDiagnosticMs >= diagnosticIntervalMs)
    {
        lastDiagnosticMs = millis();

        Serial.println("[Ariane] Systeme actif");
        Serial.print("[Ariane] Etat: ");
        Serial.println(stateService.getStateName());
        Serial.print("[Ariane] Entrees: ");
        Serial.println(inputCount);
        Serial.print("[Ariane] Sorties: ");
        Serial.println(outputCount);
    }
}