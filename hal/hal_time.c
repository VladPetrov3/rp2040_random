#include "hal_time.h"
#include "FreeRTOS.h"
#include "task.h"

uint32_t hal_time_us(void) {
    return time_us_32();
}

uint64_t hal_time_us64(void) {
    return time_us_64();
}

void hal_delay_ms(uint32_t ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}

