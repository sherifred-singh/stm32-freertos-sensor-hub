/**
 * @file display_task.c
 * @brief Implementation of FreeRTOS Consumer Task.
 * @author S. Sherifred Singh
 */

#include "display_task.h"
#include <string.h>

void DisplayTask_Init(display_stats_t *stats)
{
    if (NULL == stats) {
        return;
    }
    memset(stats, 0, sizeof(*stats));
    stats->max_temp_x10 = -32768;
}

bool DisplayTask_Step(rtos_queue_t *q,
                      rtos_wdg_supervisor_t *wdg,
                      display_stats_t *stats)
{
    if ((NULL == q) || (NULL == stats)) {
        return false;
    }

    sensor_packet_t rx_pkt;
    if (!RTOS_QueueReceive(q, &rx_pkt)) {
        return false;
    }

    stats->frames_received++;
    stats->last_packet = rx_pkt;
    if (rx_pkt.sensor_fault) {
        stats->fault_count++;
    }
    if (rx_pkt.temperature_celsius_x10 > stats->max_temp_x10) {
        stats->max_temp_x10 = rx_pkt.temperature_celsius_x10;
    }

    if (NULL != wdg) {
        RTOS_WdgCheckIn(wdg, WDG_BIT_DISPLAY);
    }
    return true;
}
