/**
 * @file main.c
 * @brief Simulation harness — runs the scheduler for N ticks and prints output.
 *
 * This replaces a real timer ISR. Each loop iteration = 1 ms tick.
 * Tasks print to stdout so you can verify scheduling without hardware.
 */

#include "scheduler.h"
#include "signal_layer.h"
#include "signal_ids.h"

#include <stdio.h>
#include <stdint.h>

/* -------------------------------------------------------------------------
 * Simulated SWC runnables (task bodies)
 * ---------------------------------------------------------------------- */

/** 1 ms task — heartbeat, fast I/O polling */
static void task_1ms(void)
{
    static uint32_t count = 0;
    count++;
    signal_write(SIG_HEARTBEAT, (int32_t)count);

    /* Print every 100 calls to avoid flooding stdout */
    if (count % 100 == 0) {
        printf("[1ms ] tick=%u  heartbeat=%u\n", scheduler_get_tick(), count);
    }
}

/** 10 ms task — voltage monitoring */
static void task_10ms(void)
{
    /* Simulate a slowly rising battery voltage: 11000–14400 mV */
    static int32_t voltage_mv = 11000;
    voltage_mv += 10;
    if (voltage_mv > 14400) voltage_mv = 11000;

    signal_write(SIG_SYS_VOLTAGE_MV, voltage_mv);
    printf("[10ms] tick=%u  voltage=%d mV\n", scheduler_get_tick(), voltage_mv);
}

/** 100 ms task — slow diagnostics */
static void task_100ms(void)
{
    int32_t hb = 0, v = 0;
    signal_read(SIG_HEARTBEAT,       &hb);
    signal_read(SIG_SYS_VOLTAGE_MV,  &v);
    printf("[100ms] tick=%u  diag: heartbeat=%d  voltage=%d mV\n",
           scheduler_get_tick(), hb, v);
}

/* -------------------------------------------------------------------------
 * Entry point
 * ---------------------------------------------------------------------- */

int main(void)
{
    const uint32_t SIM_TICKS = 500U; /* simulate 500 ms */

    scheduler_init();
    signal_layer_init();

    /* Register tasks — periods in ticks (1 tick = 1 ms) */
    scheduler_register(task_1ms,   1U);
    scheduler_register(task_10ms,  10U);
    scheduler_register(task_100ms, 100U);

    printf("=== mini-ecu-runtime simulation start (%u ms) ===\n", SIM_TICKS);

    for (uint32_t i = 0; i < SIM_TICKS; i++) {
        scheduler_tick();
    }

    printf("=== simulation end — tick=%u ===\n", scheduler_get_tick());
    return 0;
}
