/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_00222C50;

/* Emits one effect at the position held in the first quadword of pos. */
void pulse_hit_effect_spawn(PalEffectQuad *pos) {
    explosion_spawn(*pos, 0, 5, 0, 5, 5, 0, 0, 0.4f, 0.0f, 0.0f, 0.0f,
                  0, 0, 0, 0, 0, 0, 0x800, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                  0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0, 0, 0,
                  D_00222C50);
}
