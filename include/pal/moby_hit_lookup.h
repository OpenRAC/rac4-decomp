#ifndef PAL_MOBY_HIT_LOOKUP_H
#define PAL_MOBY_HIT_LOOKUP_H

#include "common.h"

typedef struct {
    u8 pad00[0x24];
    u32 flags;
    u8 pad28[0x14];
    u8 *moby;
} PalMobyHitRecord;

extern PalMobyHitRecord D_002424C0[];

u8 *func_004756A8__pal(u8 *moby, s32 mask, s32 preserve);

#endif
