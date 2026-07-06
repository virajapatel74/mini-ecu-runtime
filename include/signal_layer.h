/**
 * @file signal_layer.h
 * @brief Inter-SWC signal layer — AUTOSAR COM analogue.
 *
 * Provides a typed signal bus: software components write signals by ID
 * and other components read them. Values are 32-bit integers; for real
 * ECU work you'd extend this to support float, arrays, etc.
 *
 * Signal IDs are compile-time constants defined in signal_ids.h.
 */

#ifndef SIGNAL_LAYER_H
#define SIGNAL_LAYER_H

#include <stdint.h>

#define SIGNAL_MAX_COUNT 64U

/** Returned by signal_read() when a signal has never been written */
#define SIGNAL_INIT_VALUE (0)

/**
 * @brief Initialise the signal layer. Call before any other signal API.
 */
void signal_layer_init(void);

/**
 * @brief Write a signal value.
 *
 * @param signal_id  Signal identifier (0 … SIGNAL_MAX_COUNT-1).
 * @param value      Value to store.
 * @return  0 on success, -1 if signal_id out of range.
 */
int signal_write(uint8_t signal_id, int32_t value);

/**
 * @brief Read the latest value of a signal.
 *
 * @param signal_id   Signal identifier.
 * @param out_value   Pointer to store the result.
 * @return  0 on success, -1 on error.
 */
int signal_read(uint8_t signal_id, int32_t *out_value);

/**
 * @brief Check whether a signal has been written at least once.
 *
 * @param signal_id  Signal identifier.
 * @return  1 if written, 0 if still at init value, -1 if ID invalid.
 */
int signal_is_valid(uint8_t signal_id);

#endif /* SIGNAL_LAYER_H */
