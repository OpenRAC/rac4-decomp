#ifndef PAL_OBJECT_DATA_H
#define PAL_OBJECT_DATA_H

#include "vu0.h"

/* Partial object layout used by the object data accessors. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    u32 *data;
} PalObject;

s32 func_0047BBD8(PalObject *object);

#endif
