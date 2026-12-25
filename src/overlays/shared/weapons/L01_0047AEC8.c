/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC];
    u8 f2C;
    u8 pad2D[7];
    s32 f34;
    s32 f38;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0xAC - 0x34];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
} Hit;

extern Hit trace_result;
extern vu0_q D_00242360;
typedef struct {
    vu0_q *f0;
} Pointer;

extern vu0_q D_00221A00[];
Pointer D_00221A10 = { D_00221A00 };
Object *D_002219F8 = 0;
extern Object *moby_spawn(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Creates an object at a point, notes whether it lies on flat ground, and starts it unless the last one still waits. */
Object *func_L01_0047AEC8(vu0_q point, vu0_q normal, s32 owner) {
    vu0_q temp[1], start[1], end[1];
    Object *o = moby_spawn(0x26EA, 0x50);
    Vars *vars;
    Object *last;
    vu0_q *top;
    f32 r;

    if (o == 0) {
        return 0;
    }
    vars = o->fAC;
    o->f30 = 0xFF;
    o->f32 = 0xFF;
    o->f31 = 1;
    o->f10 = point;
    o->f20 = 0;
    vars->f10 = normal;
    vars->f34 = owner;
    vars->f38 = 0;
    temp[0] = vu0_dot_xyz(normal, *D_00221A10.f0);
    vars->f2C = vu0_read_x(temp[0]) > 0.8f;
    temp[0] = vu0_rotated_axis();
    start[0] = vu0_add_xyz(o->f10, vu0_scale_xyz(temp[0], vu0_const_x(0x3F800000)));
    r = rand_range_signed(1.4f, 2.0f);
    top = start;
    start[0] = vu0_add_x(start[0], vu0_float_x(r));
    r = rand_range_signed(1.4f, 2.0f);
    start[0] = vu0_add_y(start[0], vu0_float_x(r));
    start[0] = vu0_set_z(start[0], vu0_float_x(vu0_lane_z(o->f10) + 2.0f));
    end[0] = vu0_sub_x_xyz(start[0], vu0_const_x(0x40800000));
    if (coll_test_line(top, end, 0x80, 0, 0)
        && ((trace_result.f18 != 0 && trace_result.f18->f20 != 0xFE && trace_result.f18->f20 != 0xFD)
            || fabs_asm(vu0_lane_z(D_00242360) - vu0_lane_z(o->f10)) > 0.3f)) {
        vars->f2C = 0;
    }
    moby_set_state(o, 0, -1);
    last = D_002219F8;
    if (last != 0 && last->f20 != 0xFE && last->f20 != 0xFD && last->fBC == 0x26EA && last->f20 == 8) {
        return o;
    }
    D_002219F8 = o;
    moby_set_state(o, 8, -1);
    return o;
}
