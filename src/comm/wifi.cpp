#include <WiFi.h>
#include "wifi.h"

const char* ssid = "RNS_Family_2.4G";
const char* password = "0991399069";

void wifi_connect(){
    WiFi.begin(ssid, password);
    Serial.println("connecting wifi...");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
    }
    Serial.println("Wifi connected");
    
}