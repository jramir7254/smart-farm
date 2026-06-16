#include <WiFi.h>
#include <PubSubClient.h>
#include "mqtt_manager.h"
#include "fan.h"
#include "light.h"
#include "servo.h"
#include <iostream>
#include <string>
#include <ESP32Tone.h>
#include <LiquidCrystal_I2C.h>

constexpr const char *MQTT_SERVER = "192.168.1.195";
constexpr const int MQTT_PORT = 1883;

// FIX: Added the actual variable definition here so the linker can find it!
volatile bool triggerWatering = false;
String lcdText = "Hello";

#define BUZZERPIN 16
#define Buzzer_Chanel 3

WiFiClient espClient;
PubSubClient client(espClient);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void callback(char *topic, byte *message, unsigned int length)
{
    // Serial.print("Message arrived on topic: ");
    // Serial.print(topic);
    // Serial.print(". Message: ");
    String messageTemp;

    for (int i = 0; i < length; i++)
    {
        // Serial.print((char)message[i]);
        messageTemp += (char)message[i];
    }

    Serial.println();

    if (String(topic) == "sensors/fan/set")
    {
        toggleFan();
    }
    if (String(topic) == "sensors/led/set")
    {
        toggleLight();
    }
    if (String(topic) == "sensors/servo/set")
    {
        toggleServo();
    }
    if (String(topic) == "sensors/water/set")
    {
        Serial.println("Watering requested! Queuing task...");
        triggerWatering = true;
    }
    if (String(topic) == "sensors/lcd/set")
    {
        lcdText = messageTemp;
        lcd.clear();
        lcd.print(lcdText);
    }
    if (String(topic) == "sensors/buzzer/set")
    {
        int num = messageTemp.toInt();
        tone(BUZZERPIN, num, 500, Buzzer_Chanel);
        noTone(BUZZERPIN, Buzzer_Chanel);
    }
}

void setupMQTT()
{
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(callback);
}

bool mqttConnected()
{
    return client.connected();
}

void reconnectMQTT()
{
    while (!client.connected())
    {
        if (client.connect("ESP32_client1"))
        {
            client.subscribe("sensors/#");
        }
        else
        {
            delay(2000);
        }
    }
}

void mqttLoop()
{
    client.loop();
}

void publishFloat(const char *topic, float value)
{
    char msg[16];
    dtostrf(value, 1, 2, msg);
    client.publish(topic, msg);
}

void publishInt(const char *topic, int value)
{
    char msg[16];
    snprintf(msg, sizeof(msg), "%d", value);
    client.publish(topic, msg);
}

void publishText(const char *topic, const char *value)
{
    client.publish(topic, value);
}