#include <Arduino.h>
#include <dht11.h>
#include <analogWrite.h>
#include <ESP32_Servo.h>
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "fan.h"
#include "light.h"
#include "servo.h"
#include <LiquidCrystal_I2C.h>

#define DHT11PIN 17
#define LEDPIN 27
#define SERVOPIN 26
#define BUZZERPIN 16
#define STEAMPIN 35
#define LIGHTPIN 34
#define SOILHUMIDITYPIN 32
#define WATERLEVELPIN 33
#define RELAYPIN 25
#define PyroelectricPIN 23 // Set PIR mition sensor to 23
#define Trigpin 12         // connect trig to io12
#define Echopin 13         // connect echo to io13
int duration, distance;

dht11 DHT11;

extern volatile bool triggerWatering;
extern String lcdText;
extern LiquidCrystal_I2C lcd;

unsigned long lastPublish = 0;
const unsigned long PUBLISH_INTERVAL = 4500;
unsigned long waterStartTime = 0;

enum WaterState
{
    IDLE,
    RELAY_ON,
    RELAY_OFF_WAIT
};
WaterState currentWaterState = IDLE;

void setup()
{
    Serial.begin(115200);

    setupFan();
    setupLight();
    setupServo();
    pinMode(STEAMPIN, INPUT);
    pinMode(LIGHTPIN, INPUT);
    pinMode(SOILHUMIDITYPIN, INPUT);
    pinMode(WATERLEVELPIN, INPUT);
    pinMode(RELAYPIN, OUTPUT);
    pinMode(Trigpin, OUTPUT); // set trig pin to output mode
    pinMode(Echopin, INPUT);
    lcd.init();
    // Turn the (optional) backlight off/on
    lcd.backlight();
    // lcd.noBacklight();

    // Set the position o dcursor
    lcd.setCursor(0, 0);
    lcd.print(lcdText);

    delay(1000);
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

    // Non-blocking state machine for the water relay
    switch (currentWaterState)
    {
    case IDLE:
        if (triggerWatering)
        {
            triggerWatering = false;
            Serial.println("Starting water pump...");
            digitalWrite(RELAYPIN, HIGH);
            waterStartTime = millis();
            currentWaterState = RELAY_ON;
        }
        break;

    case RELAY_ON:
        if (millis() - waterStartTime >= 400)
        {
            digitalWrite(RELAYPIN, LOW);
            waterStartTime = millis();
            currentWaterState = RELAY_OFF_WAIT;
        }
        break;

    case RELAY_OFF_WAIT:
        if (millis() - waterStartTime >= 650)
        {
            Serial.println("Watering cycle complete.");
            currentWaterState = IDLE;
        }
        break;
    }

    unsigned long now = millis();

    if (now - lastPublish >= PUBLISH_INTERVAL)
    {
        lastPublish = now;
        publishFan();
        publishLight();
        publishServo();

        int chk = DHT11.read(DHT11PIN);
        publishFloat("sensors/temperature", DHT11.temperature);
        publishFloat("sensors/humidity", DHT11.humidity);

        float rawSteamVal = analogRead(STEAMPIN);
        Serial.print("Raw Steam Value: ");
        Serial.println(rawSteamVal);
        float steam = (rawSteamVal / 4095.0) * 100.0;
        publishFloat("sensors/steam", steam);

        int light = analogRead(LIGHTPIN);
        publishInt("sensors/light", light);

        float rawSHVal = analogRead(SOILHUMIDITYPIN);
        Serial.print("Raw Soil Humidity Value: ");
        Serial.println(rawSHVal);

        int shvalue = (rawSHVal / 4095.0) * 100.0 * 2.3;
        shvalue = shvalue > 100 ? 100 : shvalue;
        publishInt("sensors/soil_humidity", shvalue);

        float rawWLVal = analogRead(WATERLEVELPIN);
        Serial.print("Raw Water Level  Value: ");
        Serial.println(rawWLVal);

        int wlvalue = (rawWLVal / 4095.0) * 100.0 * 2.5;
        wlvalue = wlvalue > 100 ? 100 : wlvalue;
        publishInt("sensors/water_level", wlvalue);
        // int wlvalue = getAccurateWaterLevel();
        // publishInt("sensors/water_level", wlvalue);

        int ReadValue = digitalRead(PyroelectricPIN);
        publishInt("sensors/motion", ReadValue);

        digitalWrite(Trigpin, LOW);
        delayMicroseconds(2);
        digitalWrite(Trigpin, HIGH);
        delayMicroseconds(10); // Trigger the trig pin via a high level lasting at least 10us
        digitalWrite(Trigpin, LOW);
        duration = pulseIn(Echopin, HIGH); // the time of high level at echo pin
        distance = duration / 58;          // convert into distance(cm)
        publishFloat("sensors/ultrasonic", distance);
        const char *cstr = lcdText.c_str();

        publishText("sensors/lcd", cstr);
    }
} // FIX: Removed the extra stray bracket below this line