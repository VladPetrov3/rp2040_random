#include "hal_adc.h"

void hal_adc_init(void) {
    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4); // Temperature sensor
}

uint16_t hal_adc_read_temp(void) {
    return adc_read();
}

uint16_t hal_adc_read_random(void) {
    uint16_t value = adc_read();
    return value;
}