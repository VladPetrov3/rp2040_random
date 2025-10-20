#include "cli_cmds.h"
#include "cli.h"
#include "hal_uart.h"
#include "rng.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t commands_executed = 0; // кол-во выполненных команд

/* command implementations */
static cli_status_t help_cmd(int argc, char **argv) {
    (void)argv;
    hal_uart_send((uint8_t*)"Available commands:\r\n", 21);
    hal_uart_send((uint8_t*)"help        - Show this help\r\n", 31);
    hal_uart_send((uint8_t*)"stats       - System statistics\r\n", 33);
    hal_uart_send((uint8_t*)"rng seed    - Reseed RNG\r\n", 27);
    hal_uart_send((uint8_t*)"rng u32 N   - Generate N 32-bit numbers\r\n", 38);
    hal_uart_send((uint8_t*)"rng bytes N - Generate N random bytes\r\n", 38);
    commands_executed++;
    return CLI_OK;
}

static cli_status_t stats_cmd(int argc, char **argv) {
    (void)argv;
    if (argc < 1) { return CLI_E_INVALID_ARGS; }
    size_t tx, rx, drop;
    hal_uart_get_stats(&tx, &rx, &drop);
    char buf[128];
    snprintf(buf, sizeof(buf),
             "UART TX: %lu, RX: %lu, Drop: %lu\r\n", tx, rx, drop);
    hal_uart_send((uint8_t*)buf, strlen(buf));

    snprintf(buf, sizeof(buf),
             "Commands executed: %lu\r\n", commands_executed);
    hal_uart_send((uint8_t*)buf, strlen(buf));

    snprintf(buf, sizeof(buf),
             "FreeRTOS heap free: %lu bytes\r\n", xPortGetFreeHeapSize());
             //Возвращает размер свободной памяти
    hal_uart_send((uint8_t*)buf, strlen(buf));

    commands_executed++;
    return CLI_OK;
}

//init повторный для ядра ГСЧ 
static cli_status_t rng_seed_cmd(int argc, char **argv) {
    (void)argc; (void)argv;
    hal_uart_send((uint8_t*)"Reseeding RNG...\r\n", 19);
    rng_reseed();
    hal_uart_send((uint8_t*)"RNG reseeded.\r\n", 16);
    commands_executed++;
    return CLI_OK;
}

//вывести N 32-битных слов в hex.
static cli_status_t rng_u32_cmd(int argc, char **argv) {
    int count = 1;
    if (argc > 1) {
        count = atoi(argv[1]);
        if (count <= 0) count = 1;
        if (count > 100) count = 100;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "Generating %d 32-bit numbers:\r\n", count);
    hal_uart_send((uint8_t*)buf, strlen(buf));
    for (int i = 0; i < count; i++) {
        uint32_t v = rng_u32();
        snprintf(buf, sizeof(buf), "0x%08lX\r\n", v);
        hal_uart_send((uint8_t*)buf, strlen(buf));
    }
    commands_executed++;
    return CLI_OK;
}
//вывести N байт в hex
static cli_status_t rng_bytes_cmd(int argc, char **argv) {
    int count = 16;
    if (argc > 1) {
        count = atoi(argv[1]);
        if (count <= 0) count = 16;
        if (count > 256) count = 256;
    }
    uint8_t bytes[256];
    rng_bytes(bytes, count);
    char buf[64];
    snprintf(buf, sizeof(buf), "Generating %d random bytes:\r\n", count);
    hal_uart_send((uint8_t*)buf, strlen(buf));
    //Вывод в HEX формате по 16 байт в строке
    for (int i = 0; i < count; i++) {
        if (i > 0 && i % 16 == 0) {
            hal_uart_send((uint8_t*)"\r\n", 2);
        }
        snprintf(buf, sizeof(buf), "%02X ", bytes[i]);
        hal_uart_send((uint8_t*)buf, strlen(buf));
    }
    hal_uart_send((uint8_t*)"\r\n", 2);
    commands_executed++;
    return CLI_OK;
}

/* command table */
static cmd_t cmd_table[] = {
    { "help", help_cmd },
    { "stats", stats_cmd },
    { "rng_seed", rng_seed_cmd },
    { "rng_u32", rng_u32_cmd },
    { "rng_bytes", rng_bytes_cmd },
};

void cli_cmds_register(cli_t *cli) {
    cli->cmd_tbl = cmd_table;
    cli->cmd_cnt = sizeof(cmd_table) / sizeof(cmd_table[0]);
}
