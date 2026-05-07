#include "plant.h"
#include "../sensors/dht.h"
#include "../sensors/soil.h"
#include "../sensors/light.h"
#include <ArduinoJson.h>

PlantData readPlant(){
    PlantData data;

    data.temp = dht_getTemp();
    data.hum = dht_getHum();
    data.soil = soil_read();
    data.light = light_read();

    return data;
}

String plantToJson(PlantData data){
    JsonDocument doc;

    doc["temp"] = data.temp;
    doc["hum"] = data.hum;
    doc["soil"] = data.soil;
    doc["light"] = data.light;
    doc["mood"] = data.mood;

    String output;
    serializeJson(doc, output);

    return output;
}

void plant_init(){
    dht_init();
    soil_init();
    light_init();
}