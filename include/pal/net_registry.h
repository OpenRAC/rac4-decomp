#ifndef RAC4_PAL_NET_REGISTRY_H
#define RAC4_PAL_NET_REGISTRY_H

#include "common.h"

typedef struct {
    s32 tag, size, count;
} NetRegistryField;

typedef struct {
    s32 tag, count;
    u8 pad08[0x20];
    NetRegistryField **fields;
    s32 *offsets;
} NetRegistryLayout;

typedef struct {
    u8 pad00[0x18];
    s32 (*f18)(s16 *);
    u8 pad1C[0x100 - 0x1C];
    u32 limit;
    u8 pad104[0x68];
    NetRegistryLayout *layouts;
} NetRegistry;

extern NetRegistry *D_00167F38;

#endif
