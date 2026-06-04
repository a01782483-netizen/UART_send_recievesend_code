#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "Comm_UART.h"

#define TX_PIN GPIO_NUM_22
#define RX_PIN GPIO_NUM_23

extern "C" void app_main(void) {
    printf(">> ESP32-D iniciando...\n");

    Comm_UART comm(UART_NUM_1, TX_PIN, RX_PIN, 9600);

    vTaskDelay(pdMS_TO_TICKS(2000));

    int cmd = 1;

    while (true) {
        comm.send_cmd(cmd);

        vTaskDelay(pdMS_TO_TICKS(100));

        int received = comm.receive_cmd();

        if (received != -1) {
            printf(">> ESP32-D recibio respuesta: %d\n", received);
        } else {
            printf(">> ESP32-D no recibio respuesta valida\n");
        }

        cmd++;

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}