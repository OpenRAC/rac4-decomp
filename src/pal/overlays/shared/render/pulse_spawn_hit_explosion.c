/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_L01_00222C50;

/* Spawn an effect at *pos through `explosion_spawn` with fixed settings and the given colour. */
void pulse_spawn_hit_explosion(PalEffectQuad *pos, s32 arg1, s32 color) {
    explosion_spawn(*pos, 0, 5, 0, 5, 5, 0, 0, 0.4f, 0.0f, 0.0f, 0.0f,
                  0, 0, 0, 0, 0, 0, 0x800, 0, color, color, 0xFF7F40, 0xFF2000,
                  0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0, 0, 0,
                  D_L01_00222C50);
}
