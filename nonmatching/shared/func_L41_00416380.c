/* Not matching yet: BYTES 21/1048 (13 words differ) (tools/try_func.py func_L41_00416380 --diff). Not part of the build. */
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

/* All four lanes of a vector times a float given as its word. */

#define c60_x(angle, vf15)                                           \
    __extension__({                                                          \
        s32 word_;                                                         \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=j"(vf15) : "r"(word_));    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_) : "j"(vf15));            \
        lanes_;                                                              \
    })
static __inline__ void scale_at(vu0_q *quat, vu0_q axis, vu0_q lanes)
{
    *quat = vu0_scale_xyz(axis, lanes);
}
static __inline__ void sub_at(vu0_q *quat, vu0_q lanes)
{
    *quat = vu0_sub_y_w(*quat, vu0_clear(), lanes);
}
static __inline__ vu0_q read(vu0_q *v)
{
    return *v;
}
static __inline__ void mul_at(vu0_q *v, vu0_q x)
{
    *v = vu0_scale_xyz(*v, x);
}
static __inline__ void turn_at(vu0_q *out, vu0_q in, vu0_q *quat)
{
    *out = vu0_spin(in, *quat);
}
/* A vector turned around a unit axis; half is half the angle. */
#define SP(v, q) vu0_spin_acc(v, q, acc)
static __inline__ void turn_around(vu0_q *out, vu0_q in, vu0_q axis, f32 half)
{
    s32 vf15, high, word, acc;
    vu0_q lanes, quat, x;

    __asm__("lui %0, 0x3FB5" : "=r"(high));
    __asm__("ori %0, %1, 0x4F3" : "=r"(word) : "0"(high));
    lanes = c60_x(-0.05235988f, vf15);
    __asm__("qmtc2.ni %1, %0" : "=j"(x) : "r"(word));
    quat = vu0_axis_xyz(axis, lanes);
    quat = vu0_sub_y_w(quat, vu0_clear(), lanes);
    x = vu0_scale(quat, x);
    *out = vu0_rotate_quat(in, x);
}

static __inline__ f32 length_of(vu0_q v)
{
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void point_by(vu0_q *out, vu0_q *a, vu0_q *b)
{
    *out = vu0_add_apart_xyz(*a, *b);
    *out = vu0_set_w(*out, vu0_w_bits(0x3D4CCCCD));
}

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
        turn_around(&D_00375D00[i][0], D_00375D00[i][0], D_00376200[i], -0.05235988f);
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
