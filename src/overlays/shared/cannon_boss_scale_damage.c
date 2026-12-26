#include "common.h"

#include "pal/moby_hit_lookup.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
extern PalMobyHitRecord hit_records[];

// On a hit from the moby in slot +0x2C of `hit_records` (mask from the word at vars+0x2F8), scales
// the hit's +0x2C by 0.66 when the attacker's class (+0xBC) is 0x1087 or 0x108C, and by 0.2 when
// it is 0x20AB or 0x20E3.
void cannon_boss_scale_damage(u8 *moby) {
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
