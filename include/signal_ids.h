/**
 * @file signal_ids.h
 * @brief Signal ID catalogue — one constant per signal on the virtual bus.
 *
 * Add new IDs here as features are added (Month 2: door lock, power mode).
 * IDs must be < SIGNAL_MAX_COUNT (64).
 */

#ifndef SIGNAL_IDS_H
#define SIGNAL_IDS_H

/* --- Generic health signals --- */
#define SIG_HEARTBEAT           0U  /**< 1ms task alive counter */
#define SIG_SYS_VOLTAGE_MV      1U  /**< Simulated battery voltage in mV */

/* --- BCM: Door lock (Month 2 feature) --- */
#define SIG_DOOR_LOCK_CMD       10U /**< 0=unlock, 1=lock */
#define SIG_DOOR_LOCK_STATUS    11U /**< Actual lock state feedback */
#define SIG_DOOR_AJAR           12U /**< 0=closed, 1=open */

/* --- BCM: Power mode (Month 2 feature) --- */
#define SIG_POWER_MODE          20U /**< 0=off, 1=accessory, 2=run, 3=crank */
#define SIG_IGN_STATUS          21U /**< 0=off, 1=on */

#endif /* SIGNAL_IDS_H */
