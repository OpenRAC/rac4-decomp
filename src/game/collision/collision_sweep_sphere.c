/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 p4[0x14];
    s32 f18;
    u8 p1C[4];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Hit;

extern Hit D_00239740;
extern s32 D_00221348;
extern s32 D_00221E18[];
extern s32 display_list_cursor[2];
extern s32 D_00221E28[2];
extern s32 D_00221E2C[2];
extern void func_004E7830(s32);
extern s32 func_004420A0(vu0_q *, s32, s32, f32);
extern s32 func_00444710(vu0_q *, s32, f32);
extern s32 func_00444CA8(vu0_q *, s32, f32);
extern s32 func_00444ED0(vu0_q *, vu0_q *, f32, s32);
extern s32 func_004450F0(vu0_q *, vu0_q *, f32, f32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The square root of a sum of squares. */
static __inline__ f32 length_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ f32 distance_at(const vu0_q *a, vu0_q b) {
    return distance(*a, b);
}

/* Sweeps a sphere from one point to another and returns the fraction of the way to the first contact, 1 if there is none. */
f32 collision_sweep_sphere(vu0_q from, vu0_q to, s32 flags, s32 skip, f32 radius) {
    s32 acc;
    vu0_q away = vu0_sub_xyz(from, to);
    vu0_q middle = vu0_lerp_acc(from, to, vu0_const_x(0x3F000000), acc);
    s32 second = (flags >> 17) & 1;
    s32 first = (flags >> 16) & 1;
    f32 length = length_of(vu0_sum_acc(vu0_mul(away, away), vu0_ones(), acc));
    f32 fraction = 1.0f;
    f32 reach = radius + length * 0.5f;
    s32 count, i, piece;

    D_00221348 = D_00221E18[D_00221E2C[0]] + D_00221E28[0] - 0x8000;
    if (D_00221348 < display_list_cursor[0] + 0x1000) {
        func_004E7830(1);
        D_00221348 = D_00221E18[1 - D_00221E2C[0]] + D_00221E28[0] - 0x8000;
    }
    flags &= 0x2FB7;
    flags |= 0x1040;
    count = func_004420A0(&middle, flags, skip, reach);
    if (first) {
        s32 n = func_00444710(&middle, D_00221348, reach);
        count += n;
        D_00221348 -= n << 6;
    }
    if (second) {
        s32 n = func_00444CA8(&middle, D_00221348, reach);
        count += n;
        D_00221348 -= n << 6;
    }
    if (count) {
        vu0_q *normal = &D_00239740.f40;

        *normal = 0;
        if (func_00444ED0(&from, &to, radius, count)) {
            fraction = distance(D_00239740.f20, from) / length;
            vu0_normalize(&D_00239740.f40);
        }
        piece = D_00221348;
        for (i = 0; i < count; i++) {
            if (func_004450F0(&from, &to, radius, fraction, piece)) {
                fraction = distance_at(&D_00239740.f20, from) / length;
                vu0_normalize(&D_00239740.f40);
            }
            piece += 0x40;
        }
    }
    if (fraction < 1.0f) {
        vu0_q *q = &D_00239740.f30, *p = &D_00239740.f20;

        *q = *p;
        *p = vu0_scale_xyz(q[1], vu0_float_x(-radius));
        *p = vu0_add_xyz(*p, *q);
        if (D_00239740.f18 == D_00239740.f0) {
            D_00239740.f18 = 0;
        }
    }
    return fraction;
}
