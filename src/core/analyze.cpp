#include "analyze.h"

void analyzePlant(PlantData &data){

    data.mood = "HAPPY";

    if (data.soil > 3000)
    {
        data.mood = "THIRSTY";
    }
    else if (data.temp > 35)
    {
        data.mood = "HOT";
    }
    else if (data.light < 50) {
        data.mood = "SLEEPY";
    }
    else data.mood = "HAPPY";
}