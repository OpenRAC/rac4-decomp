#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_damage_get(u8 *, s32, s32);
typedef struct { u8 pad[0x3C]; u8 *moby; } HitRecord;
extern HitRecord hit_records[];

/* Reduces the damage of a pending hit on the boss by its source's class: to 66 percent for
   0x1087 and 0x108C, to 20 percent for 0x20AB and 0x20E3. */
void shield_boss_scale_damage(u8 *moby) {
    u8 *hit;
    s32 damage_mask;

    damage_mask = *(s32 *)(*(u8 **)(moby + 0xAC) + 0x2F8);
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, damage_mask, 0);
    }
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        s32 t2;
        s32 t = *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC);
        if (t == 0x1087 || t == 0x108C) {
            *(f32 *)(hit + 0x2C) = *(f32 *)(hit + 0x2C) * 0.66f;
        }
        t2 = *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC);
        if (t2 == 0x20AB || t2 == 0x20E3) {
            *(f32 *)(hit + 0x2C) = *(f32 *)(hit + 0x2C) * 0.2f;
        }
    }
}
