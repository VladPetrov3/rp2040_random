#pragma once
#include "pico/stdlib.h"
#include "hardware/adc.h"

void hal_adc_init(void);
uint16_t hal_adc_read_temp(void);
uint16_t hal_adc_read_random(void);

