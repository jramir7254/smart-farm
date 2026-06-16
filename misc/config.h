#pragma once

// WiFi
constexpr const char *WIFI_SSID = "life is a simulation";
constexpr const char *WIFI_PASS = "Scipio03.";

// MQTT
constexpr const char *MQTT_SERVER = "192.168.1.195";
constexpr const int MQTT_PORT = 1883;

// Pins
constexpr int DHT11_PIN = 17;
constexpr int LED_PIN = 27;
constexpr int SERVO_PIN = 26;
constexpr int FAN_PIN1 = 19;
constexpr int FAN_PIN2 = 18;
constexpr int STEAM_PIN = 35;
constexpr int LIGHT_PIN = 34;
constexpr int SOIL_PIN = 32;
constexpr int WATER_PIN = 33;
constexpr int RELAY_PIN = 25;

// Timing
constexpr unsigned long PUBLISH_INTERVAL = 4000;