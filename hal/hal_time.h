#pragma once
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

uint32_t hal_time_us(void); // 32 бит
void hal_delay_ms(uint32_t ms); // ms c vTaskDelay

