#include <stdio.h>

#include "obtius/kernel.h"

static int expect_status(const char *name,
                         const struct obti_boot_info *boot_info,
                         obti_status_t expected)
{
    obti_status_t actual = obti_kernel_entry(boot_info);

    if (actual != expected) {
        printf("%s: expected %d, got %d\n", name, expected, actual);
        return 1;
    }

    return 0;
}

int main(void)
{
    struct obti_boot_memory_region region = {
        .base = 0x1000,
        .length = 0x1000,
        .type = OBTI_BOOT_MEMORY_USABLE,
        .reserved = 0
    };
    struct obti_boot_info boot_info = {
        .version = OBTI_BOOT_INFO_VERSION_1,
        .struct_size = sizeof(struct obti_boot_info),
        .flags = 0,
        .memory_regions = &region,
        .memory_region_count = 1
    };

    if (expect_status("valid record",
                      &boot_info,
                      OBTI_STATUS_NOT_IMPLEMENTED) != 0) {
        return 1;
    }
    if (expect_status("null record", 0,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }

    boot_info.version++;
    if (expect_status("unsupported version", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.version = OBTI_BOOT_INFO_VERSION_1;

    boot_info.struct_size--;
    if (expect_status("short record", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.struct_size = sizeof(struct obti_boot_info);

    boot_info.struct_size += 16;
    if (expect_status("extended record", &boot_info,
                      OBTI_STATUS_NOT_IMPLEMENTED) != 0) {
        return 1;
    }
    boot_info.struct_size = sizeof(struct obti_boot_info);

    boot_info.flags = 1;
    if (expect_status("reserved flags", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.flags = 0;

    boot_info.memory_regions = 0;
    if (expect_status("missing region array", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.memory_regions = &region;

    boot_info.memory_region_count = 0;
    if (expect_status("array without regions", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.memory_region_count = 1;

    region.length = 0;
    if (expect_status("zero-length region", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    region.length = 0x1000;

    region.type = 99;
    if (expect_status("unknown region type", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    region.type = OBTI_BOOT_MEMORY_USABLE;

    region.base = (obti_u64)-1;
    region.length = 1;
    if (expect_status("overflowing region", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    region.base = 0x1000;
    region.length = 0x1000;

    boot_info.memory_region_count = (obti_u64)-1;
    if (expect_status("oversized region count", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }
    boot_info.memory_region_count = 1;

    region.reserved = 1;
    if (expect_status("reserved region field", &boot_info,
                      OBTI_STATUS_INVALID_ARGUMENT) != 0) {
        return 1;
    }

    puts("boot info validation tests passed");
    return 0;
}
