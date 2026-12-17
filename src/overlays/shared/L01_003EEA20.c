/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern PalEffectQuad D_00222B50;

/* Calls func_0041B500 on *position with fixed colour words, scale * 0.2f and D_00222B50, returning its result. */
s32 func_L01_003EEA20(PalEffectQuad *position, s32 arg1, s32 arg2, s32 arg3, f32 scale, f32 arg5)
{
    return func_0041B500(*position, 0, 0, 0, 0, 0, 0, 0, scale * 0.2f, 0.0f, arg5, scale,
        0, 1, 0, 0, 1, 0, arg1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, arg2, arg3,
        D_00222B50);
}
