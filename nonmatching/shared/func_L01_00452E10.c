/* Not matching yet: SIZE ours 284 / disc 296 (tools/try_func.py func_L01_00452E10 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q last;
    u8 pad10[8];
    f32 ground;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00473A88(void *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);

typedef struct {
    vu0_q side, front, up, back;
} Basis;

static __inline__ void step(vu0_q *out, vu0_q p, const vu0_q *axis, vu0_q k) {
    *out = vu0_add_xyz(p, vu0_scale_xyz(*axis, k));
}

static __inline__ vu0_q along(vu0_q p, const vu0_q *axis, vu0_q k) {
    return vu0_add_xyz(p, vu0_scale_xyz(*axis, k));
}

/* Moves an object one unit forward along the ground; it stops when something is in its way or the ground makes a step. */
void func_L01_00452E10(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, to;
    vu0_q one = vu0_const_x(0x3F800000);
    const vu0_q *b = moby->basis;
    f32 ground;

    vars->last = moby->pos;
    moby->pos = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->basis[0], one));
    step(&from, vars->last, &b[2], one);
    step(&to, moby->pos, &b[2], one);
    if (func_00441088(&from, &to, 2, 0, 0)) {
        func_00473A88(moby, 1, -1);
    }
    ground = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);
    if (fabs_asm(ground - vars->ground) > 0.6667f) {
        func_00473A88(moby, 1, -1);
    } else {
        moby->pos = vu0_set_z(moby->pos, vu0_float_x(ground));
    }
    vars->ground = ground;
}
