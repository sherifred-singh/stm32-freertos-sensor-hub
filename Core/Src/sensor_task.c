/**
 * @file sensor_task.c
 * @brief Implementation of FreeRTOS Sensor Producer Task.
 * @author S. Sherifred Singh
 */

#include "sensor_task.h"

static uint32_t s_sample_seq = 0U;

void SensorTask_Init(void)
{
    s_sample_seq = 0U;
}

bool SensorTask_Step(rtos_queue_t *q,
                     rtos_mutex_t *i2c_mtx,
                     rtos_wdg_supervisor_t *wdg,
                     uint32_t tick_ms,
                     bool inject_fault)
{
    if ((NULL == q) || (NULL == i2c_mtx)) {
        return false;
    }

    if (!RTOS_MutexLock(i2c_mtx, TASK_ID_SENSOR, TASK_PRIO_SENSOR)) {
        return false;
    }

    sensor_packet_t pkt;
    pkt.timestamp_ms = tick_ms;
    pkt.temperature_celsius_x10 = (int16_t)(245 + (int16_t)((s_sample_seq % 20U) * 2U));
    pkt.pressure_kpa_x10 = (uint16_t)(1013U + (s_sample_seq % 5U));
    pkt.humidity_percent = (uint8_t)(52U + (s_sample_seq % 8U));
    pkt.sensor_fault = inject_fault;
    s_sample_seq++;

    (void)RTOS_MutexUnlock(i2c_mtx, TASK_ID_SENSOR);

    bool queued = RTOS_QueueSend(q, &pkt);
    if (NULL != wdg) {
        RTOS_WdgCheckIn(wdg, WDG_BIT_SENSOR);
    }
    return queued;
}
