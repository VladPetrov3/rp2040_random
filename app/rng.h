#pragma once
#include <stdint.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

void rng_init(void);
void rng_reseed(void);
uint32_t rng_u32(void);
void rng_bytes(uint8_t *dst, size_t n);
