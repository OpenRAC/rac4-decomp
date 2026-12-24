/* Not matching yet: BYTES 77/320 (tools/try_func.py func_L00_007040C8 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_00172378[];
extern struct { f32 rate; } D_0021DDF4;

// predicts a smoothing track's position, velocity and acceleration at the current time
void func_L00_007040C8(Track *t) {
    s32 now = D_00172378[0];
    f32 seconds, half, elapsed, rate;
    vu0_q k, vel, acc, start, oldpos, oldvel, a, pos, d;

    if (now == t->fFC) {
        return;
    }
    if (t->f15C >= 0 && now >= t->f15C) {
        t->f180 = t->f170;
        t->f170 = t->f160;
        t->f15C = -1;
    }
    seconds = (f32)(now - t->fF4) / (D_0021DDF4.rate * 1000.0f);
    elapsed = (f32)(now - t->fFC);
    vel = t->f30;
    acc = t->f40;
    start = t->f70;
    oldpos = t->f90;
    a = vu0_scale_xyz(vel, vu0_float_x(seconds));
    oldvel = t->fA0;
    a = vu0_add_xyz(a, vu0_scale_xyz(acc, vu0_float_x(seconds * 0.5f * seconds)));
    start = vu0_add_xyz(start, a);
    t->f90 = start;
    oldpos = vu0_sub_xyz(oldpos, start);
    t->fA0 = oldpos;
    rate = D_0021DDF4.rate * 1000.0f;
    t->fFC = now;
    seconds = elapsed / rate;
    half = 1.0f / seconds;
    k = vu0_float_x(half);
    oldpos = vu0_scale_xyz(oldpos, k);
    oldvel = vu0_sub_xyz(oldvel, oldpos);
    t->fA0 = oldpos;
    t->fB0 = oldvel;
    t->fB0 = vu0_scale_xyz(oldvel, k);
}
