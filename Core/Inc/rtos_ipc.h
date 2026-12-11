/**
 * @file rtos_ipc.h
 * @brief Deterministic Static Queue, Priority-Inheritance Mutex & Watchdog Hub.
 * @author S. Sherifred Singh
 */

#ifndef RTOS_IPC_H
#define RTOS_IPC_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define SENSOR_QUEUE_DEPTH 16U

typedef struct {
    uint32_t timestamp_ms;
    int16_t  temperature_celsius_x10;
    uint16_t pressure_kpa_x10;
    uint8_t  humidity_percent;
    bool     sensor_fault;
} sensor_packet_t;

typedef struct {
    sensor_packet_t items[SENSOR_QUEUE_DEPTH];
    size_t          head;
    size_t          tail;
    size_t          count;
    uint32_t        overflow_count;
} rtos_queue_t;

typedef struct {
    uint8_t owner_id;
    uint8_t owner_base_prio;
    uint8_t owner_active_prio;
    bool    locked;
} rtos_mutex_t;

typedef struct {
    uint8_t  expected_mask;
    uint8_t  alive_mask;
    uint32_t reset_count;
} rtos_wdg_supervisor_t;

void RTOS_QueueInit(rtos_queue_t *q);
bool RTOS_QueueSend(rtos_queue_t *q, const sensor_packet_t *pkt);
bool RTOS_QueueReceive(rtos_queue_t *q, sensor_packet_t *out_pkt);

void RTOS_MutexInit(rtos_mutex_t *mtx);
bool RTOS_MutexLock(rtos_mutex_t *mtx, uint8_t task_id, uint8_t task_prio);
bool RTOS_MutexUnlock(rtos_mutex_t *mtx, uint8_t task_id);

void RTOS_WdgInit(rtos_wdg_supervisor_t *wdg, uint8_t expected_mask);
void RTOS_WdgCheckIn(rtos_wdg_supervisor_t *wdg, uint8_t task_bit);
bool RTOS_WdgEvaluate(rtos_wdg_supervisor_t *wdg);

#endif /* RTOS_IPC_H */
