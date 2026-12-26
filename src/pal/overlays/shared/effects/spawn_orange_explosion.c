/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_00222C50;

/* Spawn the colored effect at the position arg0 points to, scale 0.3. */
void spawn_orange_explosion(PalEffectQuad *position)
{
    explosion_spawn(*position, 0, 1, 1, 1, 1, 1, 0, 0.3f, 0.0f, 0.0f, 0.0f,
                  0, 0, 0, 0, 0, 0, 0x800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  D_00222C50);
}
