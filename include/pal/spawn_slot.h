#ifndef PAL_SPAWN_SLOT_H
#define PAL_SPAWN_SLOT_H

#include "vu0.h"

typedef struct {
    f32 x[4];
} __attribute__((aligned(16))) SpawnRotation;

/* Eight entries at spawner + 0x50, ending at +0x170. */
typedef struct SpawnSlot {
    s16 f0;
    s16 f2;
    s32 f4;
    u8 pad8[0x10];
    u8 *f18;
    u8 pad1C[8];
} SpawnSlot;

extern u8 *func_L01_0056F280(vu0_q pos, SpawnRotation rotation, SpawnSlot *slot, u8 *target, u8 *owner);
extern u8 *func_L01_0056F3C0(vu0_q pos, SpawnSlot *slot, u8 *target, u8 *owner);

#endif
