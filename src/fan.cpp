#include <Arduino.h>
#include "mqtt_manager.h"

#define FANPIN1 19 // Fan IN+ pin
#define FANPIN2 18 // Fan IN- pin
bool fanOn = 0;

void setupFan()
{
    pinMode(FANPIN1, OUTPUT);
    pinMode(FANPIN2, OUTPUT);
}

void publishFan()
{
    publishInt("sensors/fan", fanOn);
}

void turnOnFan()
{
    delay(500);
    digitalWrite(FANPIN1, HIGH);
    digitalWrite(FANPIN2, LOW);
    delay(500);
    fanOn = 1;
    publishFan();
}

void turnOffFan()
{
    digitalWrite(FANPIN1, LOW);
    digitalWrite(FANPIN2, LOW);
    fanOn = 0;
    publishFan();
}

void toggleFan()
{
    if (fanOn)
    {
        turnOffFan();
    }
    else
    {
        turnOnFan();
    }
}
