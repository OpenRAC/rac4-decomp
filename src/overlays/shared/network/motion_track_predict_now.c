/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int Q __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    vu0_q f40;
    u8 pad50[0x20];
    vu0_q f70;
    u8 pad80[0x10];
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x34];
    s32 fF4;
    s32 fF8;
    s32 fFC;
    u8 pad100[0x5C];
    s32 f15C;
    Q f160;
    Q f170;
    Q f180;
} Track;

extern s32 level_game_time[];
extern struct { f32 rate; } seconds_per_frame;

/* A vector times a number. */
static __inline__ vu0_q scaled(const vu0_q *v, f32 k) {
    return vu0_scale_xyz(*v, vu0_float_x(k));
}

/* Predicts a smoothing track's position, velocity and acceleration at the current time. */
void motion_track_predict_now(Track *t) {
    s32 now = level_game_time[0];
    f32 seconds, inverse;
    vu0_q old_place, old_speed, step, bend;

    if (now == t->fFC) {
        return;
    }
    if (t->f15C >= 0 && now >= t->f15C) {
        t->f180 = t->f170;
        t->f170 = t->f160;
        t->f15C = -1;
    }
    seconds = (f32)(now - t->fF4) / (seconds_per_frame.rate * 1000.0f);
    old_place = t->f90;
    old_speed = t->fA0;
    step = scaled(&t->f30, seconds);
    bend = scaled(&t->f40, seconds * 0.5f * seconds);
    t->f90 = vu0_add_xyz(t->f70, vu0_add_xyz(step, bend));
    seconds = (f32)(now - t->fFC) / (seconds_per_frame.rate * 1000.0f);
    t->fA0 = vu0_sub_xyz(old_place, t->f90);
    t->fFC = now;
    inverse = 1.0f / seconds;
    t->fA0 = scaled(&t->fA0, inverse);
    t->fB0 = vu0_sub_xyz(old_speed, t->fA0);
    t->fB0 = scaled(&t->fB0, inverse);
}
