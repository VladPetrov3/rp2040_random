#include "board.h"
#include "hal_uart.h"
#include "hal_adc.h"
#include "rng.h"
#include "app_tasks.h"
#include "FreeRTOS.h"
#include "task.h"

int main(void) {
    hal_uart_init();
    hal_adc_init();
    rng_init();
    app_tasks_create();
    {
        const uint8_t msg[] = "RP2040 RNG with FreeRTOS\r\n";
        hal_uart_send(msg, sizeof(msg) - 1);
    }

    vTaskStartScheduler();

    for (;;) {
        gpio_put(BOARD_LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(100));
        gpio_put(BOARD_LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    return 0;
}
