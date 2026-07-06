/**
 * @file scheduler.h
 * @brief Cyclic task scheduler — AUTOSAR OS runnable analogue.
 *
 * Tasks are registered with a period (in ticks). On each call to
 * scheduler_tick(), every task whose period has elapsed is dispatched.
 *
 * Tick resolution is application-defined (e.g. 1 tick = 1 ms).
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

#define SCHEDULER_MAX_TASKS 16U

/** Task function pointer type */
typedef void (*task_fn_t)(void);

/** Internal task descriptor */
typedef struct {
    task_fn_t fn;           /**< Function to call */
    uint32_t  period_ticks; /**< How often to run (in ticks) */
    uint32_t  last_tick;    /**< Tick count when last executed */
    uint8_t   enabled;      /**< 1 = active, 0 = suspended */
} task_t;

/**
 * @brief Initialise the scheduler. Must be called before any other API.
 */
void scheduler_init(void);

/**
 * @brief Register a cyclic task.
 *
 * @param fn            Function to execute periodically.
 * @param period_ticks  Execution period in ticks (must be > 0).
 * @return Task ID (>= 0) on success, -1 if table is full or args invalid.
 */
int scheduler_register(task_fn_t fn, uint32_t period_ticks);

/**
 * @brief Advance the scheduler by one tick and dispatch due tasks.
 *
 * Call this from your main loop or a timer ISR at the tick rate you chose.
 */
void scheduler_tick(void);

/**
 * @brief Enable a previously registered task.
 * @param task_id  ID returned by scheduler_register().
 */
void scheduler_enable(int task_id);

/**
 * @brief Suspend a task without removing it.
 * @param task_id  ID returned by scheduler_register().
 */
void scheduler_disable(int task_id);

/**
 * @brief Return the current global tick counter.
 */
uint32_t scheduler_get_tick(void);

#endif /* SCHEDULER_H */
