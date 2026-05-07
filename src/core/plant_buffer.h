#pragma once
#include "plant.h"

#define MAX_SAMPLES 6   // 60s / 10s = 6 samples

struct PlantBuffer {
    PlantData samples[MAX_SAMPLES];
    int index;
    int count;
};

void buffer_init(PlantBuffer &buf);
void buffer_add(PlantBuffer &buf, PlantData data);
PlantData buffer_average(PlantBuffer &buf);