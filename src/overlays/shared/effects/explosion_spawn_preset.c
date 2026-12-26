/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/levels.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern PalEffectQuad D_00222B50;

/* Spawns an explosion at the position with a fixed set of colors and the given scale, and
   returns the spawn result. */
s32 explosion_spawn_preset(PalEffectQuad *position, s32 arg1, s32 arg2, s32 arg3, f32 scale, f32 arg5)
{
    return explosion_spawn(*position, 0, 0, 0, 0, 0, 0, 0, scale * 0.2f, 0.0f, arg5, scale,
        0, 1, 0, 0, 1, 0, arg1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, arg2, arg3,
        D_00222B50);
}
