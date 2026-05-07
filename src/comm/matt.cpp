#include <WiFi.h>
#include <PubSubClient.h>
#include "mqtt.h"

WiFiClient espClient;
PubSubClient client(espClient);

const char* mqtt_server = "82.26.104.113";

void mqtt_init(){
    client.setServer(mqtt_server, 1883);
}

void reconnect(){
    while (!client.connected()){
        Serial.println("Mqtt connecting...");
        if(client.connect("ESP32Client", "sunson3112", "s31122546")){
            Serial.println("MQTT connected");

        }else{
            Serial.println("Fail, Try again.");
            delay(1000);
        }
    }
}

void mqtt_loop(){
    if (!client.connected()){
        reconnect();
    }
    client.loop();
}

void mqtt_send(const char* payload){
    client.publish("plant/data", payload);
}