#include <WiFi.h>

#include "wifi_manager.h"
#include "config.h"

constexpr const char *WIFI_SSID = "life is a simulation";
constexpr const char *WIFI_PASS = "Scipio03.";

void connectWiFi()
{
    delay(50);
    Serial.println();
    Serial.print("Connecting to ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASS);

    int c = 0;
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000); //
        Serial.print(".");
        c = c + 1;
        if (c > 10)
        {
            ESP.restart();
        }
    }

    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
}

bool isWiFiConnected()
{
    return WiFi.status() == WL_CONNECTED;
}