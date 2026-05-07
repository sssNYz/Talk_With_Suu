#include <Arduino.h>
#include "soil.h"

#define SOIL_PIN 34

void soil_init() {}

int soil_read(){
    int value = analogRead(SOIL_PIN);
    return value;
}