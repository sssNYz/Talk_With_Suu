#pragma once
#include <Arduino.h>

struct PlantData 
{
    float temp;
    float hum;
    int soil;
    float light;

    const char* mood;
};

PlantData readPlant();

String plantToJson(PlantData data);

void plant_init();