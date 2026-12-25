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
void func_L01_003D3FD8(Object *moby) {
    vu0_q turn[1], start[1], end[1];
    Vars *pvars = moby->fAC;
    f32 height;
    s32 found;
    u8 on;

    if (!func_L01_00598418(moby->f10)) {
        moby_set_state(moby, 6, -1);
        return;
    }
    if (pvars->f1C != 0) {
        turn[0] = 0;
        func_L00_005ED210(moby, pvars->f1C, pvars->f40, turn, &moby->f10, turn);
    }
    found = 0;
    start[0] = func_0047ADF0(moby->f10, moby->f10, -0.5f);
    end[0] = func_0047ADF0(moby->f10, moby->f10, 1.5f);
    if (coll_test_line(start, end, 2, moby, 0)) {
        found = 1;
        height = vu0_lane_z(D_00242360);
    } else {
        height = ((f32 *)end)[2];
    }
    if (found && trace_result.f18 != 0) {
        if (func_004776D8(trace_result.f18)) {
            moby->f10 = vu0_set_xy(moby->f10, trace_result.f18->f10);
            pvars->f50 = vu0_set_xy(pvars->f50, trace_result.f18->f10);
            pvars->f50 = moby->f10 = vu0_copy_z(moby->f10, trace_result.f20);
            pvars->f50 = func_0047ADF0(moby->f10, pvars->f50, -0.5f);
        } else if (pvars->f1C == 0 && func_00477FE0(trace_result.f18)) {
            pvars->f1C = trace_result.f18;
            joint_to_local_frame(moby, pvars->f1C, moby->f10, &moby->fF0, &pvars->f40, turn);
        }
    }
    on = below(vec_z(moby->f10), height);
    if (on) {
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(height));
        pvars->f10 = 0.0f;
    } else {
        if (pvars->f1C != 0) {
            pvars->f40 = vu0_sub_z(pvars->f40, vu0_load_x(pvars->f10));
        } else {
            moby->f10 = vu0_sub_z(moby->f10, vu0_load_x(pvars->f10));
        }
        pvars->f10 += 0.0027222223f;
        pvars->f10 = pvars->f10 > 0.3f ? 0.3f : pvars->f10;
    }
    pvars->f50 = func_0047ADF0(moby->f10, moby->f10, -0.5f);
}
