/* Not matching yet: BYTES 38/860 (13 words differ) (tools/try_func.py func_L01_004F20E8 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern f32 func_00453958(f32);
extern f32 func_00453B58(f32, f32);
extern void func_L01_004F2070(u8 *, u8 *, f32);
extern s32 func_L01_004F3220(s32);

typedef struct {
    f32 x, y, z, w;
} Vec;

typedef struct {
    char pad0[4];
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    char pad18[0x10];
    f32 f28;
    char pad2C[0x9C];
    s16 fC8[4];
    char padD0[0x110];
    Vec f1E0[4];
    char pad220[0x50];
    Vec f270[4];
    u8 f2B0[4];
    char pad2B4[0x10];
    s8 f2C4[4];
    f32 f2C8[4];
} Legs;

static inline f32 third_side(f32 a, f32 b, f32 angle) {
    s32 vf15;
    return sqrt_asm(a * a + b * b - 2.0f * a * b * vec_x(vu0_call_c78_lo(angle, vf15)));
}

static inline void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static inline f32 one_over(s32 count) {
    return 1.0f / count;
}

static inline f32 clamp(f32 v) {
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

static inline f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static inline f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Averages the four ground points of a walker's legs into its body heights and
 * passes on the largest amount a planted leg must be lifted. */
void func_L01_004F20E8(u8 *moby, Legs *legs) {
    f32 best = 0.0f;
    vu0_q total = vu0_zero();
    vu0_q sum;
    s32 count = 0;
    s32 i;

    qzero_r(&sum);
    for (i = 0; i < 4; i++) {
                vu0_q point = *(vu0_q *)&legs->f270[i];
        vu0_q hip;
        vu0_q away;
        f32 distance;
        total = vu0_add_xyz(total, point);
        if (legs->f2C8[i] != 0.0f) {
            total = vu0_sub_z(total, vu0_float_x(legs->fC - third_side(legs->f4, legs->f8, legs->f28 - legs->f2C8[i])));
        }
        hip = vu0_turn_point(*(vu0_q *)&legs->f1E0[i], (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
        point = vu0_sub_xyz(point, hip);
        away = vu0_copy(point);
        distance = length_xyz(away);
        if (distance < 1.6f) {
            s32 vf15;
            f32 drop = vec_z(hip) - vu0_lane_z(*(vu0_q *)&legs->f270[i]);
            f32 reach = 1.6f;
            f32 angle = func_00453B58(1.5707964f, func_00453958(length_xy(away) / reach));
            f32 near;
            f32 span;

            f32 height;
            f32 lift;

            near = distance - 1.15f;
            span = 1.6f - 1.15f;
            near = near / span;
            height = vec_x(vu0_call_c88(angle, vf15)) * 1.6f - drop;
            lift = height * (1.0f - clamp(near));
            if (best < lift) {
                best = lift;
            }
        }
        if (legs->f2B0[i] != 0 || legs->f2C4[i] >= 0) {
            if (func_L01_004F3220(legs->fC8[i]) != 0) {
                count++;
                add_to(&sum, *(vu0_q *)&legs->f270[i]);
            }
        }
    }
    total = vu0_scale_xyz(total, vu0_scalar(0x3E800000));
    legs->f14 = vec_z(total);
    if (count != 0) {
        sum = vu0_scale_xyz(sum, vu0_float_x(one_over(count)));
        legs->f10 = vu0_load_f(&((f32 *)&sum)[2]);
    } else {
        legs->f10 = vu0_load_f(&legs->f14);
    }
    func_L01_004F2070(moby, (u8 *)legs, best);
}
