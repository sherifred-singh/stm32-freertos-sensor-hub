/**
 * @file sensor_task.h
 * @brief FreeRTOS Sensor Producer Task & IPC Structures.
 * @author Sherifred Singh
 */

#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t timestamp_ms;
    int16_t temperature_celsius_x10;
    uint16_t pressure_kpa_x10;
    uint8_t humidity_percent;
    bool sensor_fault;
} sensor_packet_t;

void SensorTask_Init(void);
void SensorTask_Entry(void *argument);

#endif /* SENSOR_TASK_H */
/* STM32 FreeRTOS Producer-Consumer Sensor Hub - Real-Time Inter-Task Communication */
