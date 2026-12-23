#ifndef OBTIUS_KERNEL_H
#define OBTIUS_KERNEL_H

#include "obtius/boot.h"
#include "obtius/types.h"

/*
 * Internal AAPCS64 C boundary: a future caller passes `boot_info` in x0.
 * boot/arm64/start.S does not call this function yet.
 */
obti_status_t obti_kernel_entry(const struct obti_boot_info *boot_info);

/*
 * Validates the handoff record; valid input returns NOT_IMPLEMENTED because
 * kernel services are not started yet.
 */
obti_status_t obti_kernel_initialize(
    const struct obti_boot_info *boot_info);

#endif
