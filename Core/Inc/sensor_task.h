/**
 * @file sensor_task.h
 * @brief FreeRTOS Sensor Producer Task & IPC Structures.
 * @author S. Sherifred Singh
 */

#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H

#include "rtos_ipc.h"

#define TASK_ID_SENSOR   1U
#define TASK_PRIO_SENSOR 3U
#define WDG_BIT_SENSOR   (1U << 0U)

void SensorTask_Init(void);
bool SensorTask_Step(rtos_queue_t *q,
                     rtos_mutex_t *i2c_mtx,
                     rtos_wdg_supervisor_t *wdg,
                     uint32_t tick_ms,
                     bool inject_fault);

#endif /* SENSOR_TASK_H */
