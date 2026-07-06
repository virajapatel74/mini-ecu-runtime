/**
 * @file scheduler.c
 * @brief Cyclic task scheduler implementation.
 */

#include "scheduler.h"
#include <stddef.h>

static task_t   s_tasks[SCHEDULER_MAX_TASKS];
static int      s_task_count = 0;
static uint32_t s_tick       = 0U;

void scheduler_init(void)
{
    s_task_count = 0;
    s_tick       = 0U;
    for (unsigned int i = 0; i < SCHEDULER_MAX_TASKS; i++) {
        s_tasks[i].fn           = NULL;
        s_tasks[i].period_ticks = 0U;
        s_tasks[i].last_tick    = 0U;
        s_tasks[i].enabled      = 0U;
    }
}

int scheduler_register(task_fn_t fn, uint32_t period_ticks)
{
    if (fn == NULL || period_ticks == 0U) { return -1; }
    if ((unsigned int)s_task_count >= SCHEDULER_MAX_TASKS) { return -1; }
    int id = s_task_count;
    s_tasks[id].fn           = fn;
    s_tasks[id].period_ticks = period_ticks;
    s_tasks[id].last_tick    = s_tick;
    s_tasks[id].enabled      = 1U;
    s_task_count++;
    return id;
}

void scheduler_tick(void)
{
    s_tick++;
    for (int i = 0; i < s_task_count; i++) {
        task_t *t = &s_tasks[i];
        if (!t->enabled) { continue; }
        if ((s_tick - t->last_tick) >= t->period_ticks) {
            t->last_tick = s_tick;
            t->fn();
        }
    }
}

void scheduler_enable(int task_id)
{
    if (task_id >= 0 && task_id < s_task_count) {
        s_tasks[task_id].enabled   = 1U;
        s_tasks[task_id].last_tick = s_tick;
    }
}

void scheduler_disable(int task_id)
{
    if (task_id >= 0 && task_id < s_task_count) {
        s_tasks[task_id].enabled = 0U;
    }
}

uint32_t scheduler_get_tick(void)
{
    return s_tick;
}
