#ifndef OBTIUS_KERNEL_H
#define OBTIUS_KERNEL_H

#include "obtius/types.h"

/* C entry boundary; boot/arm64/start.S does not call it yet. */
void obti_kernel_entry(void);

/* Kernel initialization remains empty until its contract is defined. */
void obti_kernel_initialize(void);

#endif
