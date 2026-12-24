/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    struct Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Object;

typedef struct Vars {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[8];
    Object *f1C;
    u8 pad20[0x20];
    vu0_q f40;
    vu0_q f50;
} Vars;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

extern Hit D_00242340;
extern vu0_q D_00242360;
extern s32 func_L01_00598418(vu0_q);
extern void func_00473A88(void *, s32, s32);
extern void func_L00_005ED210(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004776D8(Object *);
extern s32 func_00477FE0(Object *);
extern void func_L00_005ED5A0(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);

/* Whether a is not above b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a <= b;
}

/* Keeps an object on the ground: carried along by what it stands on, else falling. */
void func_L01_003D3FD8(Object *o) {
    vu0_q turn[1], start[1], end[1];
    Vars *vars = o->fAC;
    f32 height;
    s32 found;
    u8 on;

    if (!func_L01_00598418(o->f10)) {
        func_00473A88(o, 6, -1);
        return;
    }
    if (vars->f1C != 0) {
        turn[0] = 0;
        func_L00_005ED210(o, vars->f1C, vars->f40, turn, &o->f10, turn);
    }
    found = 0;
    start[0] = func_0047ADF0(o->f10, o->f10, -0.5f);
    end[0] = func_0047ADF0(o->f10, o->f10, 1.5f);
    if (func_00441088(start, end, 2, o, 0)) {
        found = 1;
        height = vu0_lane_z(D_00242360);
    } else {
        height = ((f32 *)end)[2];
    }
    if (found && D_00242340.f18 != 0) {
        if (func_004776D8(D_00242340.f18)) {
            o->f10 = vu0_set_xy(o->f10, D_00242340.f18->f10);
            vars->f50 = vu0_set_xy(vars->f50, D_00242340.f18->f10);
            vars->f50 = o->f10 = vu0_copy_z(o->f10, D_00242340.f20);
            vars->f50 = func_0047ADF0(o->f10, vars->f50, -0.5f);
        } else if (vars->f1C == 0 && func_00477FE0(D_00242340.f18)) {
            vars->f1C = D_00242340.f18;
            func_L00_005ED5A0(o, vars->f1C, o->f10, &o->fF0, &vars->f40, turn);
        }
    }
    on = below(vec_z(o->f10), height);
    if (on) {
        o->f10 = vu0_set_z(o->f10, vu0_float_x(height));
        vars->f10 = 0.0f;
    } else {
        if (vars->f1C != 0) {
            vars->f40 = vu0_sub_z(vars->f40, vu0_load_x(vars->f10));
        } else {
            o->f10 = vu0_sub_z(o->f10, vu0_load_x(vars->f10));
        }
        vars->f10 += 0.0027222223f;
        vars->f10 = vars->f10 > 0.3f ? 0.3f : vars->f10;
    }
    vars->f50 = func_0047ADF0(o->f10, o->f10, -0.5f);
}
