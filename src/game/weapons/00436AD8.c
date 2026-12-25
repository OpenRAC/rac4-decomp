#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct State {
    u128 f0;
    u8 pad10[0x10];
    u128 f20;
    s32 pad30;
    s32 f34;
    s32 f38;
    f32 f3C;
    s32 pad40;
    s32 f44;
    s32 f48;
} State;

typedef struct Moby {
    u8 pad0[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[4];
    u64 f38;
    u8 pad40[0xAC - 0x40];
    State *fAC;
    u8 padB0[8];
    struct Moby *fB8;
} Moby;

extern Moby *moby_spawn(s32 classId, s32 privateSize);

/* Spawns a class 0x1869 moby owned by parent, stores its start and target points, a damage value
   and two settings in its pvars, and returns it, or null if none could be spawned. */
Moby *func_00436AD8(Moby *parent, u128 start, u128 target, s32 weapon_mod, f32 damage, s32 extra) {
    Moby *moby = moby_spawn(0x1869, 0x80);

    if (moby != 0) {
        State *pvars;

        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->f20 = 0;
        moby->fB8 = parent;
        pvars = moby->fAC;
        moby->f38 = parent->f38;
        moby->f10 = pvars->f0;
        pvars->f48 = extra;
        pvars->f0 = start;
        pvars->f20 = target;
        pvars->f3C = damage;
        pvars->f44 = weapon_mod;
        pvars->f38 = 0;
        pvars->f34 = 0;
    }
    return moby;
}
