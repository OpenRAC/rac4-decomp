/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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

extern Hit trace_result;
extern vu0_q D_00242360;
extern s32 func_L01_00598418(vu0_q);
extern void moby_set_state(void *, s32, s32);
extern void func_L00_005ED210(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004776D8(Object *);
extern s32 func_00477FE0(Object *);
extern void joint_to_local_frame(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);

/* Whether a is not above b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a <= b;
}

/* Keeps an object on the ground: carried along by what it stands on, else falling. */
void func_L01_004261B8(Object *o) {
    vu0_q turn[1], start[1], end[1];
    Vars *vars = o->fAC;
    f32 height;
    s32 found;
    u8 on;

    if (!func_L01_00598418(o->f10)) {
        moby_set_state(o, 4, -1);
        return;
    }
    if (vars->f3C != 0) {
        turn[0] = 0;
        func_L00_005ED210(o, vars->f3C, vars->f60, turn, &o->f10, turn);
    }
    found = 0;
    start[0] = func_0047ADF0(o->f10, o->f10, -0.5f);
    end[0] = func_0047ADF0(o->f10, o->f10, 1.5f);
    if (coll_test_line(start, end, 2, o, 0)) {
        found = 1;
        height = vu0_lane_z(D_00242360);
    } else {
        height = ((f32 *)end)[2];
    }
    if (found && trace_result.f18 != 0) {
        if (func_004776D8(trace_result.f18)) {
            o->f10 = vu0_set_xy(o->f10, trace_result.f18->f10);
            vars->f70 = vu0_set_xy(vars->f70, trace_result.f18->f10);
            vars->f70 = o->f10 = vu0_copy_z(o->f10, trace_result.f20);
            vars->f70 = func_0047ADF0(o->f10, vars->f70, -0.5f);
        } else if (vars->f3C == 0 && func_00477FE0(trace_result.f18)) {
            vars->f3C = trace_result.f18;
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
        vars->f30 += 0.0027222223f;
        vars->f30 = vars->f30 > 0.3f ? 0.3f : vars->f30;
    }
    vars->f70 = func_0047ADF0(o->f10, o->f10, -0.5f);
}
