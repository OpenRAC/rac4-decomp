/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    Vector direction;
    u8 pad10[0x90];
    f32 fA0;
    f32 fA4;
    f32 fA8;
    s16 fAC;
    s16 fAE;
    u8 padB0[4];
    s32 kind;
    f32 fB8;
    u8 fBC;
    u8 fBD;
    u8 fBE;
    u8 padBF;
    f32 fC0;
} Vars;

typedef struct {
    u8 pad0[0x10];
    Vector position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[8];
    s32 parent;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern void func_00474368(Moby *, s32, s32);

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static __inline__ void set_unit(Vector *out, const Vector *v) {
    Vector r;

    r.q = v->q;
    vu0_normalize(&r.q);
    *out = r;
}

/* Spawns an object of class 0x1C9E at a point and fills in its values; returns it, or 0 if none is free.
   With a direction it flies that way for a fixed time, without one the two times are the caller's. */
Moby *moby_1c9e_spawn(s32 owner, Vector *position, f32 f0, f32 f1, s32 kind, f32 f2, f32 f3, f32 f4, u8 a, u8 b, s16 first, s16 second, Vector *direction) {
    Moby *moby = moby_spawn_pal(0x1C9E, 0xD0);
    Vars *vars;

    if (moby == 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->state = 0;
    moby->parent = owner;
    vars = moby->vars;
    moby->position = *position;
    vars->fA0 = f0;
    vars->fA4 = f1;
    vars->kind = kind;
    vars->fB8 = f3;
    vars->fC0 = f2;
    vars->fBC = a;
    vars->fBD = b;
    vars->fA8 = f4;
    if (direction != 0) {
        set_unit(&vars->direction, direction);
        vars->fBE = 1;
        vars->fAC = 0x53;
        vars->fBD = 0;
        vars->fAE = 0x57;
    } else {
        vars->fBE = 0;
        vars->direction.q = 0;
        vars->fAC = (first * 5 + 2) / 6;
        vars->fAE = (second * 5 + 2) / 6;
    }
    func_00474368(moby, 0, -1);
    return moby;
}
