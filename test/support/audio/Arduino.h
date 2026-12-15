#pragma once
#include "../web/Arduino.h"
using portMUX_TYPE=int;
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(value) (void)(value)
#define portEXIT_CRITICAL(value) (void)(value)
#define pdMS_TO_TICKS(value) (value)
#define ESP_INTR_FLAG_LEVEL1 1
