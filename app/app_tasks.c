#include "app_tasks.h"
#include "app_cfg.h"
#include "hal_uart.h"
#include "cli.h"
#include "cli_cmds.h"
#include "rng.h"
#include "FreeRTOS.h"
#include "stream_buffer.h"
#include <string.h>
#include <stdio.h>
#include "hal_uart.h" 

#define UART_RX_LINE_BUFFER_SIZE    128
#define UART_TX_DATA_BUFFER_SIZE    256

// Task handles
TaskHandle_t uart_rx_task_handle = NULL;
TaskHandle_t cli_task_handle = NULL;
TaskHandle_t uart_tx_task_handle = NULL;
TaskHandle_t rng_entropy_task_handle = NULL;

// StreamBuffers
StreamBufferHandle_t sb_uart_tx_data = NULL;


static cli_t cli_instance;

// Вспомогательная функция для embedded-cli 
static void cli_print_to_tx_buffer(char *string) {
    if (sb_uart_tx_data != NULL && string != NULL) {
        size_t len = strlen(string); // Определяем длину строки
        if (len > 0) {
            // Пытаемся отправить строку в буфер TX
            // Используем 0 таймаут, чтобы не блокировать задачу CLI при переполнении буфера
            size_t sent = xStreamBufferSend(sb_uart_tx_data, string, len, 0);
        }
    }
}

// UART RX Task:
// читает символы из HAL-UART StreamBuffer (sb_rx),
// собирает строку до '\r' или '\n', затем отправляет строку в CLI
static void uart_rx_task(void *pvParameters) {
    (void) pvParameters;
    char linebuf[UART_RX_LINE_BUFFER_SIZE];
    size_t idx = 0;

    // Получаем handle StreamBuffer для приёма из HAL
    StreamBufferHandle_t sb_rx_handle = hal_uart_get_rx_streambuffer();
    if (sb_rx_handle == NULL) {
        for(;;) { vTaskDelay(portMAX_DELAY); } // стоп
    }

    for (;;) {
        // Читаем один байт из StreamBuffer приёма 
        char c;
        size_t received = xStreamBufferReceive(sb_rx_handle, &c, sizeof(c), portMAX_DELAY);

        if (received == sizeof(c)) { 
            if (c == '\r' || c == '\n') {
                if (idx > 0) {
                    linebuf[idx] = '\0'; // Завершаем строку
                    // Отправляем строку в CLI символ за символом
                    for (size_t i = 0; i < idx; i++) {
                        cli_put(&cli_instance, linebuf[i]);
                    }
                    cli_put(&cli_instance, '\r'); // CLI ожидает \r для разбора команды
                }
                idx = 0; // Сбрасываем индекс
            } else {
                if (idx < sizeof(linebuf) - 1) { // Проверка на переполнение
                    linebuf[idx++] = c; // Добавляем символ в буфер
                } else {
                    // Строка слишком длинная — сброс
                    idx = 0; // Сбрасываем, если буфер полон
                }
            }
        }
    }
}

// CLI Task
// вызывает парсер команд, обрабатывает ответы
// ответы отправляются через println функцию, которая использует sb_uart_tx_data
static void cli_task(void *pvParameters) {
    (void) pvParameters;
    for (;;) {
        cli_status_t st = cli_process(&cli_instance);
    }
}

// UART TX Task
// ждёт данных из sb_uart_tx_data и отправляет их через HAL
static void uart_tx_task(void *pvParameters) {
    (void) pvParameters;
    uint8_t txbuf[UART_TX_DATA_BUFFER_SIZE];
    for (;;) {
        // Ждём данные в буфере TX
        size_t received = xStreamBufferReceive(sb_uart_tx_data, txbuf, sizeof(txbuf), portMAX_DELAY);
        if (received > 0) {
            // Отправляем полученные данные через HAL
            hal_uart_send(txbuf, received);
        }
    }
}

// RNG Entropy Task
// фоновый сбор энтропии по заданному интервалу
static void rng_entropy_task(void *pvParameters) {
    (void) pvParameters;
    for (;;) {
        rng_reseed(); // вызов переинициализации ГСЧ
        vTaskDelay(pdMS_TO_TICKS(RNG_RESEED_INTERVAL_MS)); // Ожидание
    }
}

// Функция создания задач и буферов
void app_tasks_create(void) {
    // Создаём StreamBuffer для передачи данных от CLI к UART TX задаче
    sb_uart_tx_data = xStreamBufferCreate(UART_TX_DATA_BUFFER_SIZE, 1);

    if (sb_uart_tx_data == NULL) {
        return;
    }

    // Инициализация CLI
    // Устанавливаем функцию вывода, которая помещает данные в sb_uart_tx_data
    cli_instance.println = cli_print_to_tx_buffer; // Передаём указатель на нашу обёртку
    cli_cmds_register(&cli_instance); // Регистрация команд CLI
    cli_init(&cli_instance); // Инициализация CLI


    // Создаём задачи
    xTaskCreate(uart_rx_task, "UART_RX", TASK_STACK_SIZE_512, NULL,
                UART_RX_TASK_PRIORITY, &uart_rx_task_handle);
    xTaskCreate(cli_task,     "CLI",     TASK_STACK_SIZE_512, NULL,
                CLI_TASK_PRIORITY,     &cli_task_handle);
    xTaskCreate(uart_tx_task, "UART_TX", TASK_STACK_SIZE_256, NULL,
                UART_TX_TASK_PRIORITY, &uart_tx_task_handle);
    xTaskCreate(rng_entropy_task, "RNG_ENT", TASK_STACK_SIZE_256, NULL,
                RNG_ENTROPY_TASK_PRIORITY, &rng_entropy_task_handle);
}