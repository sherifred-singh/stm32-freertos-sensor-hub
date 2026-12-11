/**
 * @file rtos_ipc.c
 * @brief Static Circular Queue, Priority-Inheritance Mutex & Task WDT Engine.
 * @author S. Sherifred Singh
 */

#include "rtos_ipc.h"
#include <string.h>

void RTOS_QueueInit(rtos_queue_t *q)
{
    if (NULL == q) {
        return;
    }
    memset(q, 0, sizeof(*q));
}

bool RTOS_QueueSend(rtos_queue_t *q, const sensor_packet_t *pkt)
{
    if ((NULL == q) || (NULL == pkt)) {
        return false;
    }
    if (q->count >= SENSOR_QUEUE_DEPTH) {
        q->overflow_count++;
        return false;
    }
    q->items[q->tail] = *pkt;
    q->tail = (q->tail + 1U) % SENSOR_QUEUE_DEPTH;
    q->count++;
    return true;
}

bool RTOS_QueueReceive(rtos_queue_t *q, sensor_packet_t *out_pkt)
{
    if ((NULL == q) || (NULL == out_pkt) || (0U == q->count)) {
        return false;
    }
    *out_pkt = q->items[q->head];
    q->head = (q->head + 1U) % SENSOR_QUEUE_DEPTH;
    q->count--;
    return true;
}

void RTOS_MutexInit(rtos_mutex_t *mtx)
{
    if (NULL == mtx) {
        return;
    }
    mtx->owner_id = 0U;
    mtx->owner_base_prio = 0U;
    mtx->owner_active_prio = 0U;
    mtx->locked = false;
}

bool RTOS_MutexLock(rtos_mutex_t *mtx, uint8_t task_id, uint8_t task_prio)
{
    if (NULL == mtx) {
        return false;
    }
    if (!mtx->locked) {
        mtx->locked = true;
        mtx->owner_id = task_id;
        mtx->owner_base_prio = task_prio;
        mtx->owner_active_prio = task_prio;
        return true;
    }
    if (mtx->owner_id == task_id) {
        return true;
    }
    if (task_prio > mtx->owner_active_prio) {
        mtx->owner_active_prio = task_prio;
    }
    return false;
}

bool RTOS_MutexUnlock(rtos_mutex_t *mtx, uint8_t task_id)
{
    if ((NULL == mtx) || (!mtx->locked) || (mtx->owner_id != task_id)) {
        return false;
    }
    mtx->owner_active_prio = mtx->owner_base_prio;
    mtx->owner_id = 0U;
    mtx->locked = false;
    return true;
}

void RTOS_WdgInit(rtos_wdg_supervisor_t *wdg, uint8_t expected_mask)
{
    if (NULL == wdg) {
        return;
    }
    wdg->expected_mask = expected_mask;
    wdg->alive_mask = 0U;
    wdg->reset_count = 0U;
}

void RTOS_WdgCheckIn(rtos_wdg_supervisor_t *wdg, uint8_t task_bit)
{
    if (NULL == wdg) {
        return;
    }
    wdg->alive_mask |= task_bit;
}

bool RTOS_WdgEvaluate(rtos_wdg_supervisor_t *wdg)
{
    if (NULL == wdg) {
        return false;
    }
    bool all_alive = ((wdg->alive_mask & wdg->expected_mask) == wdg->expected_mask);
    wdg->alive_mask = 0U;
    if (!all_alive) {
        wdg->reset_count++;
    }
    return all_alive;
}
