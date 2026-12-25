/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q f0, f10, f20, f30;
    s32 f40;
    f32 f44, f48;
    s32 f4C, f50;
    f32 f54;
    s32 f58;
    u8 f5C, f5D, f5E, f5F;
    s32 f60, f64, f68;
} Vars;

typedef struct {
    vu0_q f0, f10;
    u8 f20, f21, f22, f23;
    u8 pad24[0xC];
    u8 f30, f31;
    s16 f32_;
    u16 f34;
    u8 pad36[0xAC - 0x36];
    Vars *fAC;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Spawns a spinning shot at a point, with a heading on the ground plane and two colours in random order. */
Moby *func_L06_003D0A50(Moby *owner, vu0_q pos, vu0_q dir, s32 first, s32 second, vu0_q arg5, f32 turns, f32 size) {
    Moby *moby = moby_spawn(0x11B7, 0x80);

    if (moby != NULL) {
        Vars *vars;

        moby->f30 = owner->f30;
        vars = moby->fAC;
        moby->f32_ = owner->f30;
        moby->f20 = 0;
        vars->f48 = size;
        vars->f44 = turns * 6.2831855f / 60.0f;
        vars->f54 = rand_range(0.5f, 1.0f) * (1.0f / 60.0f);
        vars->f30 = arg5;
        moby->f10 = pos;
        vars->f0 = pos;
        vars->f10 = dir;
        vars->f20 = dir;
        vars->f10 = vu0_set_z(vars->f10, vu0_const_x(0));
        vars->f10 = unit_of(vars->f10);
        moby->f31 = 0;
        moby->f34 |= 1;
        vars->f5D = first;
        vars->f5E = second;
        moby->f23 = 0x7F;
        if (rand_below(2)) {
            u8 t = vars->f5D;

            vars->f5D = vars->f5E;
            vars->f5E = t;
        }
        vars->f68 = 0x7F7F7F7F;
    }
    return moby;
}
