#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q f0;
    s32 f10;
    u8 pad14[4];
    f32 f18;
    void *f1C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x76];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q fE0;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);

/* Makes a shell object for its owner, flying along the given direction, and finds the ground below it. */
Moby *func_L01_00452C50(void *owner, vu0_q place, vu0_q dir) {
    Moby *moby = moby_spawn(0x210B, 0x40);
    Vars *vars;
    vu0_q xy;

    if (moby == NULL) {
        return NULL;
    }
    vars = moby->fAC;
    moby->f10 = place;
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->f31 = 1;
    moby->f34 |= 0x100;
    moby->fC0 = dir;
    xy = vu0_pair_const_q(0, 0);
    moby->fE0 = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
    vars->f10 = 1;
    vars->f0 = moby->f10;
    vars->f1C = owner;
    vars->f18 = collision_ground_height(moby->f10, 0, 0, 0.5f, 32.0f);
    return moby;
}
