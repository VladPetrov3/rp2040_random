#pragma once
#include "FreeRTOS.h"

// FreeRTOS configuration
#define TASK_STACK_SIZE_256     256
#define TASK_STACK_SIZE_512     512
#define TASK_STACK_SIZE_1024    1024

// Task priorities
#define UART_RX_TASK_PRIORITY     (configMAX_PRIORITIES - 1)  
#define CLI_TASK_PRIORITY         (configMAX_PRIORITIES - 2)
#define UART_TX_TASK_PRIORITY     (configMAX_PRIORITIES - 3)
#define RNG_ENTROPY_TASK_PRIORITY (configMAX_PRIORITIES - 4) 

// RNG configuration
#define RNG_RESEED_INTERVAL_MS   10000 //Константа для интервала переинициализации ГСЧ


