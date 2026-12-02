/* cflags: -ffast-math */
#include "pal/player_effect.h"

static f32 D_L01_0022298C = 0.03f;

void func_L01_00524958(s32 index)
{
    PalPlayerEffectSlot *player = (PalPlayerEffectSlot *)(D_00230380 + index * sizeof(PalPlayerEffectSlot));
    PalPlayerEffect *effect = &player->effect;

    effect->f8 = 10000.0f;
    if (effect->f4 == 0) {
        f32 remaining = effect->fC - D_L01_0022298C;
        effect->fC = remaining > 0.0f ? remaining : 0.0f;
    } else {
        effect->f4 = 0;
    }
    effect->f0 = 0;
}
