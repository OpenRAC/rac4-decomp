#ifndef PAL_PLAYER_EFFECT_H
#define PAL_PLAYER_EFFECT_H

#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
} PalPlayerEffect;

typedef struct {
    u8 pad00[0x400];
    PalPlayerEffect effect;
    u8 pad410[0x60];
} PalPlayerEffectSlot;

typedef void (*PalPlayerEffectCallback)(s32 index);

extern u8 D_00230380[];

void func_L01_0051F7E0(s32 index, s32 flag, f32 a, f32 b);
void func_L01_00524958(s32 index);
void func_L01_00537B20(s32 index, PalPlayerEffectCallback callback);

#endif
