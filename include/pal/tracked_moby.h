#ifndef PAL_TRACKED_MOBY_H
#define PAL_TRACKED_MOBY_H

#include "common.h"

typedef struct PalTrackedMobyVars {
    u8 pad00[8];
    u32 count;
    u8 pad0C[0xC];
    f32 unk18;
    f32 unk1C;
    s32 unk20[3];
    s32 unk2C;
} PalTrackedMobyVars;

typedef struct PalTrackedMoby {
    u8 pad00[0x20];
    u8 unk20;
    u8 pad21[0xAC - 0x21];
    PalTrackedMobyVars *variables;
    u8 padB0[0xC];
    s16 oclass;
} PalTrackedMoby;

extern PalTrackedMoby *D_00221D70;

#endif
