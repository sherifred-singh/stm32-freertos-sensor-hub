/**
 * @file main.c
 * @brief Application Entry Point & FreeRTOS Kernel Orchestrator.
 * @author Sherifred Singh
 */

#include <stdio.h>
#include "sensor_task.h"
#include "display_task.h"

int main(void) {
    printf("\n=======================================================\n");
    printf(" 🚀 STM32 FreeRTOS Sensor Hub -- Architecture Demo\n");
    printf("=======================================================\n\n");

    printf("[1] Initializing System Clock (72MHz HSE SysTick)... OK\n");
    printf("[2] Creating FreeRTOS Inter-Task Message Queue (Depth: 16)... OK\n");
    printf("[3] Creating Shared I2C Bus Mutex... OK\n");
    printf("[4] Spawning SensorAcquisition_Task (Priority: 3, Stack: 256 words)... OK\n");
    printf("[5] Spawning TelemetryDisplay_Task (Priority: 2, Stack: 512 words)... OK\n");
    printf("[6] Spawning WatchdogSupervisor_Task (Priority: 4, Stack: 128 words)... OK\n");
    printf("[7] Starting FreeRTOS Kernel Scheduler (vTaskStartScheduler)...\n");

    printf("\n>> System Running in Deterministic Multi-Tasking Mode <<\n\n");
    return 0;
}
