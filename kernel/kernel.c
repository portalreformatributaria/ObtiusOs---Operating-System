#include "obtius/kernel.h"

static obti_status_t obti_boot_info_validate(
    const struct obti_boot_info *boot_info)
{
    if (boot_info == 0 ||
        boot_info->version != OBTI_BOOT_INFO_VERSION_1 ||
        boot_info->struct_size < sizeof(*boot_info) ||
        boot_info->flags != 0) {
        return OBTI_STATUS_INVALID_ARGUMENT;
    }

    if ((boot_info->memory_region_count == 0) !=
        (boot_info->memory_regions == 0)) {
        return OBTI_STATUS_INVALID_ARGUMENT;
    }

    if (boot_info->memory_region_count >
        (obti_u64)-1 / sizeof(*boot_info->memory_regions)) {
        return OBTI_STATUS_INVALID_ARGUMENT;
    }

    for (obti_u64 i = 0; i < boot_info->memory_region_count; ++i) {
        const struct obti_boot_memory_region *region =
            &boot_info->memory_regions[i];

        if (region->length == 0 ||
            (region->type != OBTI_BOOT_MEMORY_USABLE &&
             region->type != OBTI_BOOT_MEMORY_RESERVED) ||
            region->reserved != 0 ||
            region->base > (obti_u64)-1 - region->length) {
            return OBTI_STATUS_INVALID_ARGUMENT;
        }
    }

    return OBTI_STATUS_OK;
}

obti_status_t obti_kernel_initialize(
    const struct obti_boot_info *boot_info)
{
    obti_status_t status = obti_boot_info_validate(boot_info);

    if (status != OBTI_STATUS_OK) {
        return status;
    }

    return OBTI_STATUS_NOT_IMPLEMENTED;
}
