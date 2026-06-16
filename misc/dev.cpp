#include <Arduino.h>

#include "config.h"
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include "sensors.h"

unsigned long lastPublish = 0;

void setup()
{

    Serial.begin(115200);

    setupSensors();

    connectWiFi();

    setupMQTT();
}

void loop()
{

    if (!mqttConnected())
    {
        reconnectMQTT();
    }

    mqttLoop();

    unsigned long now = millis();

    if (now - lastPublish >= PUBLISH_INTERVAL)
    {

        lastPublish = now;

        publishSensors();
    }
}