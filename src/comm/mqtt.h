#pragma once

void mqtt_init();
void mqtt_loop();
void mqtt_send(const char* payload);