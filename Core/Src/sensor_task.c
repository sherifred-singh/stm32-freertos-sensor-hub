/**
 * @file sensor_task.c
 * @brief Implementation of FreeRTOS Sensor Producer Task.
 * @author Sherifred Singh
 */

#include "sensor_task.h"
#include <stdio.h>

/* Simulated FreeRTOS Queue Handle */
extern void* xSensorQueue;

void SensorTask_Init(void) {
    /* Initialize sensor hardware peripherals (I2C/SPI/ADC) */
}

void SensorTask_Entry(void *argument) {
    (void)argument;
    sensor_packet_t packet;
    uint32_t tick = 0;

    for (;;) {
        /* Read physical sensor signals (simulated) */
        packet.timestamp_ms = tick * 500;
        packet.temperature_celsius_x10 = 245 + (tick % 20); /* 24.5°C to 26.5°C */
        packet.pressure_kpa_x10 = 1013;
        packet.humidity_percent = 55;
        packet.sensor_fault = false;

        /* Send packet to Queue (Wait max 10 ticks if full) */
        /* In real hardware: xQueueSend(xSensorQueue, &packet, 10); */
        
        tick++;
        /* vTaskDelay(pdMS_TO_TICKS(500)); */
        break;
    }
}
