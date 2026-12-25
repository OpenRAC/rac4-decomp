/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    s32 f4;
    u8 pad8[4];
    f32 fC;
} Effect;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x24];
    vu0_q f30;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

extern s32 D_00223610[] __attribute__((section(".sdata")));
extern vu0_q D_00375D00[4][20];
extern vu0_q D_00376200[];
extern u8 *D_002774D8[];
f32 D_002213E0 = 1.0f;
f32 D_002213F0[1] = {0.6f};
extern s32 D_002213E4;
s32 D_002213E8 = 0x207F7F7F;
s32 D_002213EC = 0x20000000;
f32 D_002213F4 = 1.3f;

extern vu0_q func_00477B90(f32);
extern Effect *func_L01_005CA0A0(vu0_q *, s32, s32, s32);
extern void func_L41_00416798(vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* A vector turned 6 degrees backwards around a unit axis. */
static __inline__ void turn_around(vu0_q *out, vu0_q in, vu0_q axis)
{
    f32 vf15;
    vu0_q lanes, quat;

    lanes = vu0_c60_apart_fp(-0.05235988f, vf15);
    quat = vu0_axis_xyz(axis, lanes);
    quat = vu0_sub_y_w(quat, vu0_clear(), lanes);
    *out = vu0_rotate_quat(in, vu0_scale_root2(quat));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v)
{
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The sum of two points, made w = 0.05. */
static __inline__ void point_by(vu0_q *out, vu0_q *a, vu0_q *b)
{
    *out = vu0_add_apart_xyz(*a, *b);
    *out = vu0_set_w(*out, vu0_w_bits(0x3D4CCCCD));
}

/* Moves a point one place down its trail and puts it behind the last ones, around the center. */
static __inline__ void step2(vu0_q *a, vu0_q *b, vu0_q *to, vu0_q center)
{
    *a = *b;
    *to = vu0_add_xyz(center, *a);
    *to = vu0_set_w(*to, vu0_w_bits(0x3D4CCCCD));
}

/* Moves the four trails around the shield, each up to 20 points long, with a
 * jittered head that stays near the shield's radius, and draws them. */
void func_L41_00416380(Moby *moby)
{
    Vars *vars = moby->fAC;
    vu0_q trail[20];
    vu0_q center;
    Effect *effect;
    s32 i;
    s32 k;
    s32 n;

    for (k = 19; k != -1; k--) {}
    center = vars->f30;
    for (i = 0; i < 4; i++) {
        s32 j;
        s32 last;
        vu0_q jitter;
        f32 length;
        f32 limit;
        vu0_q *end;

        D_00223610[i]++;
        if (D_00223610[i] >= 20) {
            D_00223610[i] = 20;
        }
        n = D_00223610[i] - 1;
        for (j = n; j > 0; j--) {
            step2(&D_00375D00[i][j], &D_00375D00[i][j - 1], &trail[n - j], center);
        }
        turn_around(&D_00375D00[i][0], D_00375D00[i][0], D_00376200[i]);
        jitter = func_00477B90(0.025f);
        D_00375D00[i][0] = vu0_add_xyz(D_00375D00[i][0], jitter);
        length = length_of(D_00375D00[i][0]);
        limit = D_002213E0 * 1.1f;
        if (limit < length) {
            D_00375D00[i][0] = vu0_scale_xyz(D_00375D00[i][0], vu0_float_x(limit / length));
        } else {
            limit = D_002213E0 * 0.9f;
            if (length < limit) {
                D_00375D00[i][0] = vu0_scale_xyz(D_00375D00[i][0], vu0_float_x(limit / length));
            }
        }
        point_by(&trail[n], &center, &D_00375D00[i][0]);
        last = D_00223610[i] - 1;
        end = &trail[last];
        effect = func_L01_005CA0A0(end, 2, 0, 1);
        if (effect != 0) {
            effect->f4 = D_002213E4 | vars->f8;
            effect->fC = D_002213F0[0] * 210000.0f;
            effect->f2 = D_002774D8[0x3E][1];
        }
        effect = func_L01_005CA0A0(end, 2, 0, 1);
        if (effect != 0) {
            effect->f4 = 0x407F7F7F;
            effect->fC = D_002213F0[0] * 0.15f * 210000.0f;
        }
        func_L41_00416798(trail, 20, 14, 14, D_002213E8, D_002213E8 & 0xFFFFFF, D_002213EC | vars->f8, D_002213EC, 0,
                          D_00223610[i] - 1, D_00223610[i], 0.02f, 0.07f, D_002213F4);
    }
}
