/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/effect_0041B550.h"

extern void *func_L01_004478E8(PalEffectQuad position, PalEffectQuad direction,
                               s32 count, u32 color, f32, f32, f32, f32, f32, f32);

void func_L01_004CB158(PalEffectQuad position, PalEffectQuad direction)
{
    func_L01_004478E8(position, direction, 25, 0x80061827U, 2.0f, 2.0f,
                       3.0f, 1.0f, 1.09f, 1.01f);
}

static inline void spawn_effect_preset(PalEffectQuad position, PalEffectQuad direction, u32 color)
{
    func_L01_004478E8(position, direction, 12, color, 2.0f, 1.0f,
                       0.7f, 1.01f, 1.1f, 0.991f);
}

void func_L01_00407168(PalEffectQuad position, PalEffectQuad direction)
{
    spawn_effect_preset(position, direction, 0x7F3070FF);
}

void func_L01_004737B0(PalEffectQuad position, PalEffectQuad direction)
{
    spawn_effect_preset(position, direction, 0x7F061827);
}
