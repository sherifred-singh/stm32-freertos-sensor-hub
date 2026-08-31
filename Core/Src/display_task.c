/**
 * @file display_task.c
 * @brief Implementation of FreeRTOS Consumer Task.
 * @author Sherifred Singh
 */

#include "display_task.h"
#include "sensor_task.h"
#include <stdio.h>

void DisplayTask_Init(void) {
    /* Initialize Display / UART Telemetry */
}

void DisplayTask_Entry(void *argument) {
    (void)argument;
    sensor_packet_t rx_packet;

    for (;;) {
        /* In real hardware:
           if (xQueueReceive(xSensorQueue, &rx_packet, portMAX_DELAY) == pdTRUE) {
               printf("[TELEMETRY] T: %d.%d C | P: %d kPa | H: %d %%\n",
                      rx_packet.temperature_celsius_x10 / 10,
                      rx_packet.temperature_celsius_x10 % 10,
                      rx_packet.pressure_kpa_x10 / 10,
                      rx_packet.humidity_percent);
           }
        */
        (void)rx_packet;
        break;
    }
}
