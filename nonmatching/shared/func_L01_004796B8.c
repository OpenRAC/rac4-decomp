/* Not matching yet: BYTES 185/640 (71 words differ) (tools/try_func.py func_L01_004796B8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x2EF0];
    void *f2EF0;
} Owner;

typedef struct {
    u8 p0[0x48];
    f32 f48;
    u8 p4C[0x60 - 0x4C];
    vu0_q f60;
    u8 p70[0x80 - 0x70];
    vu0_q f80;
    u8 p90[0x98 - 0x90];
    Owner *f98;
    u8 p9C[0xA4 - 0x9C];
    u8 fA4;
    u8 pA5[3];
    u8 fA8;
    u8 pA9[3];
    u8 fAC;
    u8 fAD;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
} Message;

typedef struct {
    u8 p0[8];
    s32 f8;
    u8 pC[0x258 - 0xC];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} NetState;

extern NetState D_00172160;
extern s32 D_00212100;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* For a rocket flying at a local hero: when it is about to reach him with a clear line, tells the
   other players (message with status 2). */
void func_L01_004796B8(Moby *rocket, vu0_q *target_pos, vu0_q *target_velocity, f32 range) {
    Vars *vars = rocket->vars;
    vu0_q predicted_rocket;
    vu0_q predicted_target;
    f32 dist;
    s32 will_hit;

    if (vars->fAD == 0 || vars->fAC != 0) {
        return;
    }
    if (!(range <= vars->f48 * 2.9f)) {
        return;
    }
    predicted_rocket = vu0_add_xyz(rocket->pos, vu0_scale_xyz(vars->f60, vu0_from_float(vars->f48 * 2.0f)));
    predicted_target = vu0_add_xyz(*target_pos, vu0_scale_xyz(*target_velocity, vu0_scalar(0x40000000)));
    predicted_target = vu0_add_xyz(predicted_target, vars->f80);
    if (!(distance(predicted_target, predicted_rocket) <= vars->f48)) {
        return;
    }
    if (func_00441088(&predicted_rocket, &predicted_target, 0x1002, vars->f98->f2EF0, 0) != 0) {
        return;
    }
    dist = distance(*target_pos, predicted_rocket);
    if (func_00441088(&predicted_rocket, target_pos, 0x1002, vars->f98->f2EF0, 0) != 0) {
        return;
    }
    will_hit = 0;
    if (dist <= vars->f48) {
        will_hit = 1;
    } else {
        predicted_rocket = vu0_add_xyz(rocket->pos, vu0_scale_xyz(vars->f60, vu0_from_float(vars->f48)));
        if (distance(*target_pos, predicted_rocket) <= vars->f48) {
            will_hit = 1;
        }
    }
    if (will_hit) {
        Message msg;

        msg.b0 = vars->fA4;
        msg.b1 = 2;
        msg.b2 = vars->fA8;
        if (D_00172160.f258 == 0) {
            func_01E9E270(D_00172160.f7F8 | 0x40, D_00172160.f8, -1, D_00212100, 3, &msg);
        }
    }
}
