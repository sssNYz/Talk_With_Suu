#include <Arduino.h>
#include <DHT.h>
#include "dht.h"

#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

void dht_init()
{
    dht.begin();
}

float dht_getTemp(){
    return dht.readTemperature();
}

float dht_getHum(){
    return dht.readHumidity();
}