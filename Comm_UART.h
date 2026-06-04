#pragma once

#include "driver/uart.h"
#include "driver/gpio.h"

class Comm_UART {
public:
    Comm_UART(uart_port_t uart, gpio_num_t tx, gpio_num_t rx, int baud = 9600);

    void send_cmd(int cmd);
    int receive_cmd();

private:
    uart_port_t _uart;
};