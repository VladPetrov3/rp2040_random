#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "stream_buffer.h"

void hal_uart_init(void);
bool hal_uart_send(const uint8_t *data, size_t len);
char hal_uart_getc_blocking(void);
size_t hal_uart_get_stats(size_t *tx, size_t *rx, size_t *drop);

// Getters для StreamBuffer
StreamBufferHandle_t hal_uart_get_rx_streambuffer(void);
StreamBufferHandle_t hal_uart_get_tx_streambuffer(void);