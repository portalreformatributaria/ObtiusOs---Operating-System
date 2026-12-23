/*
 * ObtiKernel ARM64 startup placeholder.
 * A real entry point must follow the selected device's boot protocol.
 * This file intentionally does not attempt to boot or modify hardware.
 */
.text
.align  2
.global obti_arch_placeholder
.type   obti_arch_placeholder, %function
obti_arch_placeholder:
    ret
.size obti_arch_placeholder, .-obti_arch_placeholder
