#include "Comm_UART.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

Comm_UART::Comm_UART(uart_port_t uart, gpio_num_t tx, gpio_num_t rx, int baud) {
    _uart = uart;

    uart_config_t config = {};
    config.baud_rate = baud;
    config.data_bits = UART_DATA_8_BITS;
    config.parity = UART_PARITY_DISABLE;
    config.stop_bits = UART_STOP_BITS_1;
    config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    config.source_clk = UART_SCLK_DEFAULT;

    uart_driver_install(_uart, 1024, 0, 0, NULL, 0);
    uart_param_config(_uart, &config);
    uart_set_pin(_uart, tx, rx, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    uart_flush_input(_uart);
}

void Comm_UART::send_cmd(int cmd) {
    char buf[32];

    snprintf(buf, sizeof(buf), "%d\n", cmd);
    uart_write_bytes(_uart, buf, strlen(buf));

    printf(">> Mande: %d\n", cmd);
}

int Comm_UART::receive_cmd() {
    uint8_t buf[32];
    int total = 0;

    while (true) {
        uint8_t c;
        int len = uart_read_bytes(_uart, &c, 1, pdMS_TO_TICKS(50));

        if (len <= 0) {
            break;
        }

        if (c == '\n') {
            break;
        }

        if (c == '\r') {
            continue;
        }

        if (total < 31) {
            buf[total++] = c;
        }
    }

    if (total > 0) {
        buf[total] = '\0';

        char *endptr;
        int val = strtol((char *)buf, &endptr, 10);

        if (*endptr == '\0') {
            return val;
        } else {
            printf(">> Dato invalido recibido: %s\n", buf);
            return -1;
        }
    }

    return -1;
}