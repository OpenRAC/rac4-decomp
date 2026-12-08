#ifndef PAL_L41_TOWER_SLOTS_H
#define PAL_L41_TOWER_SLOTS_H

#include "common.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} TowerDisplaySlot;

typedef struct {
    u8 pad0[0x20];
    TowerDisplaySlot displaySlots[3];
    u8 pad5C[0x594 - 0x5C];
    u8 group1[10];
    u8 group2[10];
    u8 group3[10];
    u8 pad5B2[2];
    s32 slotWords[10];
} TowerSlots;

extern TowerSlots D_0036D600;

#endif
