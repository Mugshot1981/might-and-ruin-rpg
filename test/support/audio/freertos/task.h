#pragma once
#include <stdint.h>
#define pdPASS 1
int xTaskCreatePinnedToCore(void(*)(void*),const char*,uint32_t,void*,int,void*,int);
void vTaskDelay(uint32_t);
void vTaskDelete(void*);
