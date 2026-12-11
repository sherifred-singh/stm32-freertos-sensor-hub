/**
 * @file main.c
 * @brief STM32 FreeRTOS Sensor Hub -- Deterministic C99 Integration & Verification.
 * @author S. Sherifred Singh
 */

#include <stdio.h>
#include <assert.h>
#include "rtos_ipc.h"
#include "sensor_task.h"
#include "display_task.h"

int main(void)
{
    printf("=== STM32 FreeRTOS Sensor Hub -- Architecture Verification ===\n\n");

    rtos_queue_t sensor_queue;
    rtos_mutex_t i2c_mutex;
    rtos_wdg_supervisor_t wdg;
    display_stats_t display_stats;

    RTOS_QueueInit(&sensor_queue);
    RTOS_MutexInit(&i2c_mutex);
    RTOS_WdgInit(&wdg, (uint8_t)(WDG_BIT_SENSOR | WDG_BIT_DISPLAY));
    SensorTask_Init();
    DisplayTask_Init(&display_stats);

    /* 1. Producer-Consumer Queue Round-Trip + Watchdog Health Check */
    for (uint32_t cycle = 0U; cycle < 6U; cycle++) {
        bool inject_fault = (5U == cycle);
        assert(SensorTask_Step(&sensor_queue, &i2c_mutex, &wdg, cycle * 500U, inject_fault));
        assert(DisplayTask_Step(&sensor_queue, &wdg, &display_stats));
        assert(RTOS_WdgEvaluate(&wdg));
    }
    assert(display_stats.frames_received == 6U);
    assert(display_stats.fault_count == 1U);
    assert(wdg.reset_count == 0U);
    printf("1. Producer->Queue->Consumer verified (%lu frames, %lu fault, 0 WDT resets)\n",
           (unsigned long)display_stats.frames_received,
           (unsigned long)display_stats.fault_count);

    /* 2. Priority Inheritance Verification: Display (prio 2) holds mutex, Sensor (prio 3) contends */
    assert(RTOS_MutexLock(&i2c_mutex, TASK_ID_DISPLAY, TASK_PRIO_DISPLAY));
    assert(i2c_mutex.owner_active_prio == TASK_PRIO_DISPLAY);
    assert(!RTOS_MutexLock(&i2c_mutex, TASK_ID_SENSOR, TASK_PRIO_SENSOR));
    assert(i2c_mutex.owner_active_prio == TASK_PRIO_SENSOR); /* Priority boosted */
    assert(RTOS_MutexUnlock(&i2c_mutex, TASK_ID_DISPLAY));
    assert(i2c_mutex.owner_active_prio == TASK_PRIO_DISPLAY); /* Priority restored */
    printf("2. Priority Inheritance Mutex verified (prio 2 -> boosted 3 -> restored 2)\n");

    /* 3. Queue Overflow Protection (16 slots max) */
    RTOS_QueueInit(&sensor_queue);
    for (uint32_t i = 0U; i < SENSOR_QUEUE_DEPTH; i++) {
        assert(SensorTask_Step(&sensor_queue, &i2c_mutex, NULL, i * 100U, false));
    }
    assert(!SensorTask_Step(&sensor_queue, &i2c_mutex, NULL, 9999U, false));
    assert(sensor_queue.overflow_count == 1U);
    printf("3. Queue overflow guard verified (16 accepted, 17th dropped safely)\n");

    /* 4. Watchdog Fault Detection when DisplayTask misses check-in */
    RTOS_QueueInit(&sensor_queue);
    assert(SensorTask_Step(&sensor_queue, &i2c_mutex, &wdg, 1000U, false));
    assert(!RTOS_WdgEvaluate(&wdg));
    assert(wdg.reset_count == 1U);
    printf("4. Watchdog supervisor caught missing consumer check-in (reset_count=%lu)\n",
           (unsigned long)wdg.reset_count);

    return 0;
}
