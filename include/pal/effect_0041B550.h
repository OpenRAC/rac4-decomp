#ifndef PAL_EFFECT_0041B550_H
#define PAL_EFFECT_0041B550_H

#include "common.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

s32 func_0041B550(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

/* Shared settings between the position and extra arguments of func_0041B550. */
#define PAL_COLORED_EFFECT_ARGS(scale) \
    0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, (scale), 0.0f, 0.0f, 2.0f, \
    0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, \
    0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0

#endif
