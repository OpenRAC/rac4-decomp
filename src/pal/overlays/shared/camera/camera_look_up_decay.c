/* cflags: -ffast-math */
#include "pal/player_effect.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

static f32 D_L01_0022298C = 0.03f;

/* Clears the camera's look-up target for the next frame and, if none was set, lowers the look-up
   weight toward zero. */
void camera_look_up_decay(s32 index)
{
    PalPlayerEffectSlot *player = (PalPlayerEffectSlot *)(cameras + index * sizeof(PalPlayerEffectSlot));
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
