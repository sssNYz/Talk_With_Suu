#include "plant_buffer.h"

void buffer_init(PlantBuffer &buf) {
    buf.index = 0;
    buf.count = 0;
}

void buffer_add(PlantBuffer &buf, PlantData data){
    buf.samples[buf.index] = data;
    buf.index = (buf.index + 1) % MAX_SAMPLES;

    if (buf.count < MAX_SAMPLES){
        buf.count++;
    }
}

PlantData buffer_average(PlantBuffer &buf){
    PlantData avg = {0};

    for (int i = 0; i < buf.count; i++){
        avg.temp += buf.samples[i].temp;
        avg.hum += buf.samples[i].hum;
        avg.soil += buf.samples[i].soil;
        avg.light += buf.samples[i].light;
    }

    if (buf.count > 0){
        avg.temp /= buf.count;
        avg.hum /= buf.count;
        avg.soil /= buf.count;
        avg.light /= buf.count;
    }

    return avg;
}

