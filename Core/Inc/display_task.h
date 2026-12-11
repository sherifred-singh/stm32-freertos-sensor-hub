/**
 * @file display_task.h
 * @brief FreeRTOS Consumer / Display & Diagnostics Task.
 * @author S. Sherifred Singh
 */

#ifndef DISPLAY_TASK_H
#define DISPLAY_TASK_H

#include "rtos_ipc.h"

#define TASK_ID_DISPLAY   2U
#define TASK_PRIO_DISPLAY 2U
#define WDG_BIT_DISPLAY   (1U << 1U)

typedef struct {
    uint32_t        frames_received;
    uint32_t        fault_count;
    int16_t         max_temp_x10;
    sensor_packet_t last_packet;
} display_stats_t;

void DisplayTask_Init(display_stats_t *stats);
bool DisplayTask_Step(rtos_queue_t *q,
                      rtos_wdg_supervisor_t *wdg,
                      display_stats_t *stats);

#endif /* DISPLAY_TASK_H */
