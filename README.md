# STM32 FreeRTOS Multi-Task Sensor Hub & IPC

A production-style **FreeRTOS** multi-tasking firmware application designed for **STM32 ARM Cortex-M** microcontrollers.

Demonstrates **Producer-Consumer Inter-Process Communication (IPC)**, mutex protection for shared hardware peripherals, and watchdog supervision.

---

## RTOS Task & IPC Architecture

```text
┌─────────────────────────────────┐
│     Sensor Acquisition Task     │ (Priority: High)
│    - Reads I2C / SPI Sensors    │
└────────────────┬────────────────┘
                 │
                 │ [xQueueSend]
                 ▼
┌─────────────────────────────────┐
│     FreeRTOS Message Queue      │ (Depth: 16 Packets)
└────────────────┬────────────────┘
                 │
                 │ [xQueueReceive]
                 ▼
┌─────────────────────────────────┐
│     Display & Telemetry Task    │ (Priority: Normal)
│   - Formats & Transmits Telemetry│
└─────────────────────────────────┘
```

### Engineering Highlights:
- **Thread-Safe Shared Bus Access:** Uses FreeRTOS Mutexes (`xSemaphoreCreateMutex`) to prevent I2C bus collisions.
- **Decoupled Producer-Consumer:** Sensor sampling rate is independent of telemetry baud rate.
- **Watchdog Supervisor:** Dedicated task kicks the hardware watchdog (IWDG) only when all tasks report alive status.

---

## License
Released under the [MIT License](LICENSE). Designed by **Sherifred Singh**.
