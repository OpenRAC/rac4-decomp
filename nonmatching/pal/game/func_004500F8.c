/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
/* PAL near miss. SIZE ours 2276 / disc 2260.
 * Check: python3 tools/check_func.py --version pal func_004500F8 nonmatching/pal/game/func_004500F8.c --diff */
#include "common.h"
#include "vu0.h"

extern vu0_q *D_00221370;
extern u32 *D_00221374;
extern f32 (*D_L00_00222358)[2];
extern vu0_q D_00229CC0;
extern void func_0044DBE0(void *context, s32 texture);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DFE0(void *, s32, s32, s32);
extern u32 func_00454480(u32, u32, f32);
extern void func_00476C00(vu0_q *, vu0_q *);
extern void func_004FF260(vu0_q *, f32);

static __inline__ u32 fade_target(u32 color, s32 mode) {
    u32 target;

    switch (mode) {
    case 0:
    case 1:
    case 5:
    case 9:
        target = color & 0xFF000000;
        break;
    default:
        target = color & 0xFFFFFF;
        break;
    }
    return target;
}

/* Puts v at out, on the way through memory. */
static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q r[1];

    r[0] = v;
    *out = r[0];
}

/* v on the way through memory. */
static __inline__ vu0_q stored(vu0_q v) {
    vu0_q r[1];

    r[0] = v;
    return r[0];
}

/* v turned by three rows; w comes from v. */
#define TURN(v, x, y, z, acc)                                                            \
    __extension__({                                                                      \
        vu0_q r_;                                                                        \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=j"(r_) : "l"(acc), "j"(v));              \
        r_;                                                                              \
    })

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
static __inline__ f32 clamp(f32 t) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (t < 0.0f) {
        t = 0.0f;
    }
    return t;
}

/* v made one unit long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The point on the unit circle at an angle; w stays. */
static __inline__ vu0_q on_circle(vu0_q p, f32 angle) {
    f32 t[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    t[0] = vec_x(lanes);
    t[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(p, vu0_pack(vu0_pair(vu0_word(t[0]), 0), vu0_pair(vu0_word(t[1]), 0)));
}

/* How much of the target colour a point takes: from 0 to 1 with the angle between the surface and the line of sight. */
#define SHADE(t, point, p, normals, from, scale, acc)                          \
    {                                                                          \
        vu0_q normal, view;                                                    \
                                                                               \
        normal = unit(TURN(p, normals[0], normals[1], normals[2], acc));       \
        view = unit(vu0_sub_xyz(point, D_00229CC0));                           \
        t = fabs_asm(vu0_stored_x(vu0_sum_acc(vu0_mul(normal, view), vu0_ones(), acc))); \
        t = MAX(MIN((t - from) * scale, 1.0f), 0.0f);                          \
    }

/* One ring of the tube: every second corner of the strip, from side on. */
#define RING(side)                                                             \
    {                                                                          \
        u32 c;                                                                 \
                                                                               \
        angle += delta;                                                        \
        blend += step;                                                         \
        left = rings - 1;                                                      \
        p = on_circle(p, angle);                                               \
        c = func_00454480(color, target, blend);                               \
        z -= 1.0f;                                                             \
        for (i = side; i < 22; i += 2) {                                       \
            f32 part;                                                          \
                                                                               \
            put(&D_00221370[i], vu0_turn4_row(p, matrix[0], matrix[1], matrix[2], matrix[3], acc)); \
            SHADE(part, D_00221370[i], p, normals, from, scale, acc);          \
            D_00221374[i] = func_00454480(target, c, part);                    \
            D_L00_00222358[i][1] = z;                                          \
            p = TURN(p, turn[0], turn[1], turn[2], acc);                                    \
        }                                                                      \
        func_0044DFE0(&D_00221370, 22, 1, 1);                                  \
        rings = left;                                                          \
    }

/* Draw a tube of `count` rings along Z that fades from the colour to its blend target, and where it is seen from the side. */
void func_004500F8(s32 unused, vu0_q *matrix, s32 texture, f32 z, u32 color, s32 count, s32 mode, f32 from, f32 scale) {
    vu0_q normals[3];
    vu0_q turn[3];
    vu0_q p;
    u32 target;
    s32 rings, left, few;
    s32 i, acc;
    f32 step;
    f32 blend;
    f32 angle;
    f32 delta;

    func_00476C00(normals, matrix);
    delta = 0.31415927f;
    vu0_transpose3(normals, normals);
    func_0044DBE0(&D_00221370, texture);
    func_0044D960(&D_00221370, mode, 1, 1);
    target = fade_target(color, mode);
    p = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
    {
        vu0_q start;
        f32 part;
        u32 c;

        z = z - (f32)(s32)z + 7.0f;
        put(&start, vu0_turn4_row(p, matrix[0], matrix[1], matrix[2], matrix[3], acc));
        SHADE(part, start, p, normals, from, scale, acc);
        c = func_00454480(target, color, part);
        for (i = 0; i < 22; i++) {
            D_L00_00222358[i][0] = (i / 2) & 1;
            if ((i ^ 1) & 1) {
                D_00221370[i] = start;
                D_00221374[i] = c;
                D_L00_00222358[i][1] = z;
            }
        }
    }
    func_004FF260(turn, 0.62831855f);
    if (count < 0) {
        step = 0.0f;
        count = -count;
    } else {
        step = 1.0f / count;
    }
    angle = blend = 0.0f;
    few = count < 11;
    rings = 10;
    if (few) {
        rings = count;
    }
    if (rings != 0) {
    again:
        RING(1);
        if (rings != 0) {
            RING(0);
            if (rings != 0) {
                goto again;
            }
        }
    }
}
