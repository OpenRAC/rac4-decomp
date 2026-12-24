/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

extern s32 D_0021DDB8;
extern s32 D_002224A8;
extern f32 func_004756D0(f32, f32, f32);
extern void func_0046C880(void *, s32, vu0_q *);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static inline vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static inline void scale_to(vu0_q *out, const vu0_q *v, f32 k) {
    *out = vu0_scale_xyz(*v, vu0_float_x(k));
}

static inline void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Draws the flame layers behind the three engines of the object: two at the sides, one in the middle. */
void func_L15_00500770(u8 *moby) {
    vu0_q m[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    f32 scroll, side_mul, len_mul, alpha_mul;
    s32 i, j, color;

    scroll = (f32)(D_0021DDB8 % 6) / 6.0f;
    side_mul = func_004756D0(1.0f, 1.0f, 1.0f);
    len_mul = func_004756D0(0.0f, 1.0f, 1.0f);
    alpha_mul = func_004756D0(1.0f, 1.0f, 1.0f);
    func_0046C880(moby, 0, m);
    for (i = 0; i < 3; i++) {
        func_0046C880(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0xBFB9999A), vu0_pair_const_q(0xBFA00000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 age, length, side;

            age = (f32)((D_0021DDB8 + j * 2) % 10) / 10.0f;
            if ((u8)odd) {
                age += 0.5f;
                if (1.0f < age) age -= 1.0f;
            }
            age *= age;
            side = (age * -0.32f + 0.4f) * side_mul;
            length = age * 3.2f * len_mul + 0.8f;
            color = func_00453C68(0x80406080, 0xD0204080, age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            func_L00_005B7820(&D_002224A8, q, 0x15, color, 5, 1, scroll + age + (f32)odd * 0.5f);
        }
    }
    for (i = 0; i < 3; i++) {
        func_0046C880(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0x3FB9999A), vu0_pair_const_q(0xBFA00000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 age, length, side;

            age = (f32)((D_0021DDB8 + j * 2) % 10) / 10.0f;
            if ((u8)odd) {
                age += 0.5f;
                if (1.0f < age) age -= 1.0f;
            }
            age *= age;
            side = (age * -0.32f + 0.4f) * side_mul;
            length = age * 3.2f * len_mul + 0.8f;
            color = func_00453C68(0x80406080, 0xD0204080, age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            func_L00_005B7820(&D_002224A8, q, 0x15, color, 5, 1, scroll + age + (f32)odd * 0.5f);
        }
    }
    for (i = 0; i < 3; i++) {
        func_0046C880(moby, 0, m);
        nozzle[0] = vu0_turn4(join(vu0_pair_const_q(0xC0000000, 0), vu0_pair_const_q(0x40900000, 0)), m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (j = 0; j < 4; j++) {
            s32 odd = i & 1;
            f32 age, length, side;

            age = (f32)((D_0021DDB8 + j * 2) % 10) / 10.0f;
            if ((u8)odd) {
                age += 0.5f;
                if (1.0f < age) age -= 1.0f;
            }
            age *= age;
            side = (age * -0.32f + 0.4f) * side_mul;
            length = age * 3.2f * len_mul + 0.8f;
            color = func_00453C68(0x80406080, 0xD0204080, age);
            color = (color & 0xFFFFFF) | ((s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul) << 24);
            scale_to(&q[0], &m[2], side);
            scale_to(&q[1], &m[1], side);
            scale_to(&q[2], &m[0], length);
            sub_to(&q[3], &m[3], &q[2]);
            func_L00_005B7820(&D_002224A8, q, 0x15, color, 5, 1, scroll + age + (f32)odd * 0.5f);
        }
    }
}
