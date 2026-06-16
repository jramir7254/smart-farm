#include <Arduino.h>
#include "mqtt_manager.h"
#include <ESP32Servo.h>

// #include <ESP32_Servo.h>

#define SERVOPIN 26 // Servo pin

bool servoOpen = 0;

Servo myservo;

void setupServo()
{
    myservo.attach(SERVOPIN);
}

void publishServo()
{
    publishInt("sensors/servo", servoOpen);
}

void openServo()
{
    Serial.println("Opening servo");
    servoOpen = 1;
    myservo.write(180);
    delay(500);

    publishServo();
}

void closeServo()
{
    Serial.println("Closing servo");

    myservo.write(80);
    delay(500);
    servoOpen = 0;

    publishServo();
}

void toggleServo()
{
    if (servoOpen)
    {
        closeServo();
    }
    else
    {
        openServo();
    }
}
