#include "obtius/kernel.h"

obti_status_t obti_kernel_entry(const struct obti_boot_info *boot_info)
{
    return obti_kernel_initialize(boot_info);
}
