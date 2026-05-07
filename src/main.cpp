#include <Arduino.h>
#include "core/plant.h"
#include "comm/wifi.h"
#include "comm/mqtt.h"
#include "core/analyze.h"
#include "output/oled.h"
#include "core/plant_buffer.h"

PlantBuffer buffer;

// timers
unsigned long lastRead = 0;
unsigned long lastSend = 0;

const int READ_INTERVAL = 10000;   // 10 sec
const int SEND_INTERVAL = 60000;  // 60 sec


void setup() {
  Serial.begin(115200);
  Serial.println("Hi, I'm Suu !");

  plant_init();
  buffer_init(buffer);

  wifi_connect();
  mqtt_init();
  oled_init();

  
}

nnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnn 
