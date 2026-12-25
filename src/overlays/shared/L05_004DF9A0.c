/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x130];
    vu0_q f130;
    u8 pad140[4];
    void *f144;
    u8 pad148[0x258 - 0x148];
    s32 side;
    s32 delay;
} Vars;

typedef struct {
    u8 pad00[0x54];
    u8 f54;
    u8 f55;
    u8 pad56[0xAC - 0x56];
    Vars *vars;
    u8 padB0[2];
    s16 fB2;
    u8 padB4[0xC];
    vu0_q fC0;
} Moby;

typedef struct {
    s32 f00[10];
    f32 rate;
    s32 f2C[3];
} Stats;

extern void func_004737F0(void *, s32, f32);
extern s32 func_L00_005EE1D8(void *, f32);
extern void func_00473868(void *, s32, s32, f32);
extern f32 func_L01_0064EEA8(f32);
extern void func_0046C880(void *, s32, vu0_q *);
extern void func_L05_004DF3B8(Moby *, vu0_q *, u32, s32, s32, s32);
extern Stats *func_L00_00701468(s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), ones);
    return vu0_read_x(saved[0]);
}

#define RESIZE(v, length, held, ones, out)                                                               \
    {                                                                                                    \
        vu0_q saved[2];                                                                                  \
        vu0_q sum;                                                                                       \
        s32 q, bits;                                                                                     \
                                                                                                         \
        vu0_resize_begin(&v, length, vu0_sum_lo_xyz(vu0_mul(out, out), ones), held, out, sum, q);        \
        saved[0] = sum;                                                                                  \
        bits = vu0_low_word(sum);                                                                        \
        if (bits) {                                                                                      \
            vu0_resize_product(out, held, q)                                                             \
        } else {                                                                                         \
            out = vu0_clear_xyz(out);                                                                    \
        }                                                                                                \
    }

/* Fires from one hand after the other at a target while one is in reach, and sets the wait until the next shot. */
void func_L05_004DF9A0(Moby *moby, s32 active, s32 fast) {
    Vars *vars = moby->vars;

    if (active == 0) {
        if (moby->f55 & 2) {
            func_004737F0(moby, 2, 0.0f);
        }
        vars->delay = -1;
        return;
    }
    if (vars->delay < 0) {
        vars->delay = 0;
    }
    if (func_L00_005EE1D8(vars->f144, 1.0f) || func_L00_005EE1D8(vars->f144, 7.0f)) {
        vu0_q m[4];
        vu0_q way;
        f32 speed, along;
        vu0_q aim, first, second;

        if (moby->f54 != (vars->side ^ 1)) {
            func_00473868(moby, vars->side ^ 1, 4, 4.0f);
        }
        speed = func_L01_0064EEA8(1.0f);
        func_0046C880(moby, vars->side + 2, m);
        aim = vu0_sub_xyz(vars->f130, m[3]);
        way = aim;
        first = vu0_ones();
        along = dot(aim, m[0], first);
        second = first;
        if (along > 0.0f) {
            RESIZE(aim, speed, first, second, aim)
            way = aim;
        } else {
            RESIZE(moby->fC0, speed, second, first, aim)
            way = aim;
        }
        func_L05_004DF3B8(moby, &way, 0xFFFFFFFF, vars->side, -1, moby->fB2);
        if (fast) {
            Stats stats = *func_L00_00701468(3);

            vars->delay = 8.0f / stats.rate;
        } else {
            vars->delay = 8;
        }
    }
}
