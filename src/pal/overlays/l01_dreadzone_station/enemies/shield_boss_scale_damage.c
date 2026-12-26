#include "pal/moby_hit_lookup.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* Reduces the damage of a pending hit on the boss by its source's class: to 66 percent for
   0x1087 and 0x108C, to 20 percent for 0x20AB and 0x20E3. */
void shield_boss_scale_damage(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 mask = *(s32 *)(vars + 0x2F8);
    u8 *hit;
    u8 *source;

    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, mask, 0);
    }
    if (hit == NULL || *(u8 **)(hit + 0x20) == NULL) {
        return;
    }
    source = *(u8 **)(hit + 0x20);
    if (*(s16 *)(source + 0xBC) == 0x1087 || *(s16 *)(source + 0xBC) == 0x108C) {
        *(f32 *)(hit + 0x2C) *= 0.66f;
    }
    source = *(u8 **)(hit + 0x20);
    if (*(s16 *)(source + 0xBC) == 0x20AB || *(s16 *)(source + 0xBC) == 0x20E3) {
        *(f32 *)(hit + 0x2C) *= 0.2f;
    }
}
