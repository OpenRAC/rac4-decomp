#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct HomingShotVars {
    u128 start_position;
    u8 pad10[0x10];
    u128 target_position;
    s32 pad30;
    s32 f34;
    s32 f38;
    f32 damage;
    s32 pad40;
    s32 weapon_mod;
    s32 f48;
} HomingShotVars;

typedef struct Moby {
    u8 pad0[0x10];
    u128 f10;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[4];
    u64 light_word;
    u8 pad40[0xAC - 0x40];
    HomingShotVars *pvars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

extern Moby *moby_spawn_pal(s32 classId, s32 privateSize);

/* Spawns a class 0x1869 moby owned by parent, stores its start and target points, a damage value
   and two settings in its pvars, and returns it, or null if none could be spawned. */
Moby *homing_device_fire_shot(Moby *parent, u128 start, u128 target, s32 weapon_mod, f32 damage, s32 extra) {
    Moby *moby = moby_spawn_pal(0x1869, 0x80);

    if (moby != 0) {
        HomingShotVars *pvars;

        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->state = 0;
        moby->parent = parent;
        pvars = moby->pvars;
        moby->light_word = parent->light_word;
        moby->f10 = pvars->start_position;
        pvars->f48 = extra;
        pvars->start_position = start;
        pvars->target_position = target;
        pvars->damage = damage;
        pvars->weapon_mod = weapon_mod;
        pvars->f38 = 0;
        pvars->f34 = 0;
    }
    return moby;
}
