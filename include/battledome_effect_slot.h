#ifndef BATTLEDOME_EFFECT_SLOT_H
#define BATTLEDOME_EFFECT_SLOT_H

#include "common.h"

typedef union {
    f32 value;
    s32 bits;
} BattledomeEffectWord;

typedef struct {
    u8 flag;
    u8 pad1[3];
    BattledomeEffectWord at4;
    BattledomeEffectWord at8;
} BattledomeEffectSlot;

extern BattledomeEffectSlot D_375CD0[];

#endif
