#ifndef PAL_NET_TRANSFER_FIELD_H
#define PAL_NET_TRANSFER_FIELD_H

#include "common.h"

typedef struct {
    s32 arg;
    u32 field;
    s32 size;
    s32 count;
    u8 *source;
    u8 *destination;
} NetTransferArgs;

typedef struct {
    u8 pad00[4];
    s32 size;
    s32 count;
    s32 type;
    s32 reserved;
    s32 mode;
    union {
        float threshold;
        s32 (*transfer)(NetTransferArgs *);
    } comparison;
} NetField;

#endif
