#ifndef OBTIUS_BOOT_H
#define OBTIUS_BOOT_H

#include "obtius/arch/arm64/types.h"

#define OBTI_BOOT_INFO_VERSION_1 1U

typedef enum {
    OBTI_BOOT_MEMORY_USABLE = 1,
    OBTI_BOOT_MEMORY_RESERVED = 2
} obti_boot_memory_type_t;

struct obti_boot_memory_region {
    obti_u64 base;
    obti_u64 length;
    obti_u32 type;
    obti_u32 reserved;
};

struct obti_boot_info {
    obti_u32 version;
    obti_u32 struct_size;
    obti_u64 flags;
    const struct obti_boot_memory_region *memory_regions;
    obti_u64 memory_region_count;
};

_Static_assert(sizeof(struct obti_boot_memory_region) == 24,
               "ARM64 boot memory region ABI changed");
_Static_assert(sizeof(struct obti_boot_info) == 32,
               "ARM64 boot info ABI changed");

#endif
