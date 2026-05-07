#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>
#include "light.h"

BH1750 lightMeter;

void light_init()
{
    Wire.begin(21,22);
    lightMeter.begin();
}

float light_read()
{
    float lux = lightMeter.readLightLevel();
    return lux;
}