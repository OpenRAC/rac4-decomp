/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[0x44];
    struct Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x12];
    vu0_q fD0;
    u8 padE0[0x18];
    f32 fF8;
} Moby;

typedef struct Vars {
    u8 pad0[0x6C4];
    Moby *f6C4;
    u8 pad6C8[0x18];
    vu0_q f6E0;
} Vars;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    s32 pad1C;
    vu0_f4 f20;
} Hit;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Info;

extern Hit trace_result;

extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Info *func_0048F440(Moby *);

/* Where the object goes to stand behind its target: beside it, on the ground there.
   A target that stands on another object is replaced by that one. */
void func_L01_004A5B20(Moby *moby, Moby **target, vu0_q *out) {
    Vars *vars = moby->fAC;
    s32 tries;

    if (*target == NULL) {
        *out = moby->f10;
        return;
    }
    tries = 1;
    for (;;) {
        vu0_q low;
        vu0_q high;
        vu0_q *to = &low;
        vu0_q *from = &high;
        vu0_q step;
        f32 distance;
        Moby *other;
        Info *info;

        *out = vu0_sub_xyz((*target)->f10, vars->f6E0);
        *out = vu0_set_z(*out, vu0_const_x(0x3F000000));
        distance = 2.2f;
        if (vars->f6C4->fBC == 0x2639) {
            distance = 3.2f;
        }
        step = vu0_resize_xy(out, distance);
        *out = vu0_add_xyz((*target)->f10, step);
        other = *target;
        if (other->fBC == 0x2073) {
            f32 angle = math_atan2(vec_x(*out) - vec_x(other->f10), vec_y(*out) - vec_y(other->f10));

            if (angle_sub(other->fF8, angle) > 0.0f) {
                step = vu0_scale_xyz(vu0_neg_xyz((*target)->fD0), vu0_lit_x(2.2f));
            } else {
                step = vu0_scale_xyz((*target)->fD0, vu0_lit_x(2.2f));
            }
            *out = vu0_add_xyz((*target)->f10, step);
        }
        low = *out;
        high = *out;
        low = vu0_sub_z(low, vu0_lit_x(3.0f));
        high = vu0_add_z(high, vu0_const_x(0x40400000));
        if (!coll_test_line(from, to, 0, moby, 0)) {
            return;
        }
        *out = vu0_set_z(*out, vu0_float_x(vu0_lane_z(*(const vu0_q *)&trace_result.f20)));
        *out = vu0_set_w(*out, vu0_w_float(-vu0_lane_z(*(const vu0_q *)&trace_result.f20)));
        if (trace_result.f18 == NULL || tries >= 4) {
            return;
        }
        info = func_0048F440(trace_result.f18);
        if (info == NULL || info->f8 != 1 || trace_result.f18->f67) {
            return;
        }
        tries++;
        *target = trace_result.f18;
    }
}
