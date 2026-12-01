#ifndef OVERLAY_TABLE_00358FA0_H
#define OVERLAY_TABLE_00358FA0_H

#include "common.h"

enum { ACTOR_TABLE_CAPACITY = 20 };

typedef int ActorTableQuad __attribute__((mode(TI)));

typedef struct {
    u32 id;
    u8 pad04[0x24C];
    ActorTableQuad f250, f260;
    u8 pad270[0x40];
    s32 f2B0, f2B4;
    struct ActorTableTarget *f2B8, *f2BC;
    u8 pad2C0[0x18];
    s32 f2D8;
    s16 f2DC;
    u8 pad2DE[6];
    s16 f2E4, f2E6;
    f32 f2E8, f2EC;
    s32 f2F0;
    u8 pad2F4[4];
    s32 f2F8;
    u8 pad2FC[4];
    s32 f300, f304;
    s32 f308;
    u8 pad30C[4];
    s32 f310, f314;
    u8 pad318[0xC];
    struct ActorTableMethods *f324;
    s32 f328, f32C;
    u8 pad330[0x10];
} ActorEntry;

typedef char ActorTableEntrySizeCheck[(sizeof(ActorEntry) == 0x340) ? 1 : -1];

extern ActorEntry D_00358FA0[ACTOR_TABLE_CAPACITY];

/* SN GCC emits the retail gp accesses for a small-data definition in each
 * translation unit. The weak definitions share one counter at link time. */
s32 D_002206C4 __attribute__((weak)) = 0;

#endif
