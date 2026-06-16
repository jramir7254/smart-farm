#include <Arduino.h>
#include "mqtt_manager.h"

#define LEDPIN 27 // LED pin

bool lightOn = 0;

void setupLight()
{
    pinMode(LEDPIN, OUTPUT);
}

void publishLight()
{
    publishInt("sensors/led", lightOn);
}

void turnOnLight()
{
    delay(500);
    digitalWrite(LEDPIN, HIGH);
    delay(500);
    lightOn = 1;
    publishLight();
}

void turnOffLight()
{
    digitalWrite(LEDPIN, LOW);
    lightOn = 0;
    publishLight();
}

void toggleLight()
{
    if (lightOn)
    {
        turnOffLight();
    }
    else
    {
        turnOnLight();
    }
}
