/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_L01_00222C50;

/* Spawn the colored effect at the position the argument points to. */
void tracer_shot_spawn_effect(PalEffectQuad *position)
{
    explosion_spawn(*position, 0, 5, 5, 5, 5, 5, 0, 0.45f, 0.0f, 0.0f, 0.0f,
                  0, 1, 1, 0, 0, 1, 0x800, 0, 0x38D024, 0x38D024, 0x38D024,
                  0x38D024, 0x38D024, 0x38D024, 0x7F38D024, 0x2838D024,
                  0x38D024, 0, 0, 0, D_L01_00222C50);
}
