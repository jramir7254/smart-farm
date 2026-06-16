#pragma once

void setupMQTT();

void mqttLoop();

bool mqttConnected();

void reconnectMQTT();

void publishFloat(const char *topic, float value);

void publishInt(const char *topic, int value);

void publishText(const char *topic, const char *value);