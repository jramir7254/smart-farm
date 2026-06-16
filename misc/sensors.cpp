// #include <Arduino.h>
// #include <dht11.h>

// #include "config.h"
// #include "mqtt_manager.h"
// #include "sensors.h"

// dht11 DHT11;

// float readSteam()
// {
//     return analogRead(STEAM_PIN) / 4095.0 * 100.0;
// }

// int readLight()
// {
//     return analogRead(LIGHT_PIN);
// }

// void setupSensors()
// {
//     pinMode(STEAM_PIN, INPUT);
//     pinMode(LIGHT_PIN, INPUT);
// }

// void publishSensors()
// {

//     DHT11.read(DHT11_PIN);

//     publishFloat("sensors/steam", readSteam());

//     publishInt("sensors/light", readLight());

//     publishFloat("sensors/temperature", DHT11.temperature);

//     publishText("sensors/fan", fanOn ? "ON" : "OFF");
// }