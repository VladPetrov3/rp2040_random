#pragma once

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "stream_buffer.h"
/*app_tasks.h*/
// Task handles
extern TaskHandle_t uart_rx_task_handle;
extern TaskHandle_t cli_task_handle;
extern TaskHandle_t uart_tx_task_handle;
extern TaskHandle_t rng_entropy_task_handle;

// Queues / StreamBuffers
extern StreamBufferHandle_t sb_uart_rx_line;  // для строк, получаемых по UART
extern StreamBufferHandle_t sb_uart_tx_data;  // для данных, которые нужно отправить по UART

void app_tasks_create(void);

