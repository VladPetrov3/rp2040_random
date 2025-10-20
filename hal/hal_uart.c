#include "hal_uart.h"
#include "board.h"
#include "FreeRTOS.h"
#include "stream_buffer.h"
#include "task.h"
#include "hardware/uart.h"
#include "hardware/irq.h"

#define UART_RX_BUFFER_SIZE   256
#define UART_TX_BUFFER_SIZE   256

static StreamBufferHandle_t sb_rx = NULL;
static StreamBufferHandle_t sb_tx = NULL;

static volatile size_t tx_count = 0;
static volatile size_t rx_count = 0;
static volatile size_t drop_count = 0;

// обработчик прерывания
static void uart_irq_handler(void) {
    BaseType_t higherPriorityWoken = pdFALSE;
    
    // rx
    while (uart_is_readable(HAL_UART_ID)) { // пока есть данные в uart
        uint8_t c = uart_getc(HAL_UART_ID); // читаем по одному 
        rx_count++;
        if (xStreamBufferSendFromISR(sb_rx, &c, sizeof(c), &higherPriorityWoken) != sizeof(c)) {
            drop_count++;
        }
    }

    // tx
    while (uart_is_writable(HAL_UART_ID)) { // можно отправить данные
        uint8_t c;
        if (xStreamBufferReceiveFromISR(sb_tx, &c, sizeof(c), &higherPriorityWoken) == sizeof(c)) {
            uart_putc(HAL_UART_ID, c); // кладем по дному 
            tx_count++;
        } else {
            uart_set_irq_enables(HAL_UART_ID, true, false);
            break;
        }
    }
    // на случай если во время прерывания появилась задача с более высоким приоритетм   
    portYIELD_FROM_ISR(higherPriorityWoken);
}

void hal_uart_init(void) {
    uart_init(HAL_UART_ID, HAL_UART_BAUDRATE);
    gpio_set_function(HAL_UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(HAL_UART_RX_PIN, GPIO_FUNC_UART);
    uart_set_fifo_enabled(HAL_UART_ID, false);
    uart_set_format(HAL_UART_ID, 8, 1, UART_PARITY_NONE);

    // Create StreamBuffers
    sb_rx = xStreamBufferCreate(UART_RX_BUFFER_SIZE, 1);
    sb_tx = xStreamBufferCreate(UART_TX_BUFFER_SIZE, 1);

    // Setup IRQ
    int uart_irq = (HAL_UART_ID == uart0 ? UART0_IRQ : UART1_IRQ);
    irq_set_exclusive_handler(uart_irq, uart_irq_handler);
    irq_set_enabled(uart_irq, true);

    uart_set_irq_enables(HAL_UART_ID, true, false);
}

bool hal_uart_send(const uint8_t *data, size_t len) {
    size_t sent = xStreamBufferSend(sb_tx, data, len, pdMS_TO_TICKS(10)); // configTICK_RATE_HZ 1000
    if (sent < len) {
        drop_count += (len - sent);
    }
    uart_set_irq_enables(HAL_UART_ID, true, true);
    return (sent == len);
}

char hal_uart_getc_blocking(void) {
    uint8_t c = 0;
    xStreamBufferReceive(sb_rx, &c, sizeof(c), portMAX_DELAY);
    return (char)c;
}

size_t hal_uart_get_stats(size_t *tx, size_t *rx, size_t *drop) {
    if (tx)   *tx   = tx_count;
    if (rx)   *rx   = rx_count;
    if (drop) *drop = drop_count;
    return (tx_count + rx_count);
}
StreamBufferHandle_t hal_uart_get_rx_streambuffer(void) {
    return sb_rx;
}


StreamBufferHandle_t hal_uart_get_tx_streambuffer(void) {
    return sb_tx;
}
