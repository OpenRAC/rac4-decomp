/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    struct Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Object;

typedef struct Vars {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[8];
    Object *f3C;
    u8 pad40[0x20];
    vu0_q f60;
    vu0_q f70;
} Vars;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

extern Hit D_L01_00242440;
extern vu0_q D_00239860;
extern s32 func_L01_0059C740(vu0_q);
extern void func_00474368(void *, s32, s32);
extern void func_L00_005EFC10(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern vu0_q func_0047B728(vu0_q, vu0_q, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00478000(Object *);
extern s32 func_00478908(Object *);
extern void joint_to_local_frame(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);

/* Whether a is not above b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a <= b;
}

/* Keeps an object on the ground: carried along by what it stands on, else falling. */
void func_L01_00426E10(Object *o) {
    vu0_q turn[1], start[1], end[1];
    Vars *vars = o->fAC;
    f32 height;
    s32 found;
    u8 on;

    if (!func_L01_0059C740(o->f10)) {
        func_00474368(o, 4, -1);
        return;
    }
    if (vars->f3C != 0) {
        turn[0] = 0;
        func_L00_005EFC10(o, vars->f3C, vars->f60, turn, &o->f10, turn);
    }
    found = 0;
    start[0] = func_0047B728(o->f10, o->f10, -0.5f);
    end[0] = func_0047B728(o->f10, o->f10, 1.5f);
    if (coll_test_line(start, end, 2, o, 0)) {
        found = 1;
        height = vu0_lane_z(D_00239860);
    } else {
        height = ((f32 *)end)[2];
    }
    if (found && D_L01_00242440.f18 != 0) {
        if (func_00478000(D_L01_00242440.f18)) {
            o->f10 = vu0_set_xy(o->f10, D_L01_00242440.f18->f10);
            vars->f70 = vu0_set_xy(vars->f70, D_L01_00242440.f18->f10);
            vars->f70 = o->f10 = vu0_copy_z(o->f10, D_L01_00242440.f20);
            vars->f70 = func_0047B728(o->f10, vars->f70, -0.5f);
        } else if (vars->f3C == 0 && func_00478908(D_L01_00242440.f18)) {
            vars->f3C = D_L01_00242440.f18;
            joint_to_local_frame(o, vars->f3C, o->f10, &o->fF0, &vars->f60, turn);
        }
    }
    on = below(vec_z(o->f10), height);
    if (on) {
        o->f10 = vu0_set_z(o->f10, vu0_float_x(height));
        vars->f30 = 0.0f;
    } else {
        if (vars->f3C != 0) {
            vars->f60 = vu0_sub_z(vars->f60, vu0_load_x(vars->f30));
        } else {
            o->f10 = vu0_sub_z(o->f10, vu0_load_x(vars->f30));
        }
        vars->f30 += 0.00392f;
        vars->f30 = vars->f30 > 0.3f ? 0.3f : vars->f30;
    }
    vars->f70 = func_0047B728(o->f10, o->f10, -0.5f);
}
