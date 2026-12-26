#include "common.h"

typedef struct Moby {
    u8 pad0[0x54];
    u8 anim_id;
} Moby;

typedef struct Hero {
    u8 pad0[0x7E8];
    s32 anim_layer_handles[3];
    s32 f7F4;
    u8 pad7F8[0x2318 - 0x7F8];
    s32 weapon_id;
    u8 pad231C[0x25D4 - 0x231C];
    s32 state_type;
    u8 pad25D8[0x2663 - 0x25D8];
    u8 weapons_disabled;
    u8 pad2664[0x2671 - 0x2664];
    u8 f2671;
    u8 pad2672[0x2E20 - 0x2672];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
} Hero;

/* Returns 0 if f2663 is set; else 1 when the f2671/f2318/f25D4/arg1 and f7E8[arg1]/f7F4 tests pass, then 0 again for f25D4 15 with f2318 2, f2EF0->f54 0x3E, f2E20 <= 0, or listed f2318/f54 pairs. */
s32 func_L01_00674A90(Hero *hero, s32 arg1, s32 arg2)
{
    s32 allowed;

    allowed = 0;
    if (hero->weapons_disabled != 0) {
        return 0;
    }
    if ((hero->f2671 == 2 && hero->weapon_id != 2) || (hero->weapon_id == 15 && hero->state_type != 6 && arg1 == 0)) {
        if (hero->anim_layer_handles[arg1] == 0 || hero->f7F4 != 0) {
            allowed = 1;
        }
    }
    if (allowed != 0 && arg2 >= 22) {
        allowed = 1;
    }
    if (hero->state_type == 15 && hero->weapon_id == 2) {
        allowed = 0;
    }
    if (hero->moby->anim_id == 0x3E) {
        allowed = 0;
    }
    if (hero->health <= 0.0f) {
        allowed = 0;
    }
    if ((hero->weapon_id == 6 || hero->weapon_id == 7 || hero->weapon_id == 3 || hero->weapon_id == 8 || hero->weapon_id == 9 || hero->weapon_id == 16)
        && (hero->moby->anim_id == 0x5B || hero->moby->anim_id == 0x5C)) {
        allowed = 0;
    } else if (hero->weapon_id == 5 && (hero->moby->anim_id == 0x5E || hero->moby->anim_id == 0x5F)) {
        allowed = 0;
    } else if (hero->weapon_id == 2 && hero->moby->anim_id == 0x5D) {
        allowed = 0;
    } else if ((hero->weapon_id == 10 || hero->weapon_id == 4) && (hero->moby->anim_id == 0x60 || hero->moby->anim_id == 0x61)) {
        allowed = 0;
    }
    return allowed;
}
