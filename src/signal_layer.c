/**
 * @file signal_layer.c
 * @brief Inter-SWC signal layer implementation.
 */

#include "signal_layer.h"
#include <stddef.h>

typedef struct {
    int32_t value;
    uint8_t written;
} signal_entry_t;

static signal_entry_t s_signals[SIGNAL_MAX_COUNT];

void signal_layer_init(void)
{
    for (unsigned int i = 0; i < SIGNAL_MAX_COUNT; i++) {
        s_signals[i].value   = SIGNAL_INIT_VALUE;
        s_signals[i].written = 0U;
    }
}

int signal_write(uint8_t signal_id, int32_t value)
{
    if (signal_id >= SIGNAL_MAX_COUNT) { return -1; }
    s_signals[signal_id].value   = value;
    s_signals[signal_id].written = 1U;
    return 0;
}

int signal_read(uint8_t signal_id, int32_t *out_value)
{
    if (signal_id >= SIGNAL_MAX_COUNT || out_value == NULL) { return -1; }
    *out_value = s_signals[signal_id].value;
    return 0;
}

int signal_is_valid(uint8_t signal_id)
{
    if (signal_id >= SIGNAL_MAX_COUNT) { return -1; }
    return (int)s_signals[signal_id].written;
}
