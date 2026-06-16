#pragma once
#include <ESP32Servo.h>

extern bool servoOpen;

extern Servo myservo;

void setupServo();
void publishServo();
void openServo();
void closeServo();
void toggleServo();
