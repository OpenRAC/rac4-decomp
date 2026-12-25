/* Not matching yet: BYTES 6/940 (4 words differ) (tools/try_func.py func_004AB408 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* A player's menu: its places, the place of the free pointer and the chosen place, -1 for none. */
typedef struct {
    u8 pad000[0x1C];
    s32 places[64];
    u8 pad11C[8];
    f32 x;
    f32 y;
    u8 pad12C[0x40];
    s32 chosen;
} Menu;

extern Menu D_00308B80[];

extern s32 func_004AB190(s32);
extern f32 func_00453928(f32);
extern void func_00504550(s32, f32 *, f32 *);
extern s32 func_00505B20(void);

/* The length of a vector on the screen. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Copies a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector on the screen made one unit long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_unit_xy(&r);
    return r;
}

/* What a direction that is not straight ahead adds to a distance. */
static __inline__ f32 miss_of(f32 ahead, f32 part) {
    return (ahead - part) * 0.25f;
}

/* A point of the screen. */
static __inline__ vu0_q point_at(const f32 *x, const f32 *y) {
    vu0_q xy = vu0_load_pair(*x, *y);
    vu0_q zw = vu0_pair_const_q(0, 0);

    return vu0_join(xy, zw);
}

/* Whether a direction is more than 85 degrees off. */
static __inline__ s32 is_off(f32 part) {
    return part < func_00453928(1.4835298f);
}

/* Moves the choice of a menu to the nearest place in the direction of the pad's buttons; says whether there is one. */
s32 func_004AB408(s32 pad) {
    s32 player = func_00505B20();
    vu0_q way, front, from, to;
    vu0_q pair = vu0_pair_const_q(0, 0);
    f32 x, y, to_x, to_y;
    f32 least;
    s32 best, chosen, i;

    way = vu0_join(pair, pair);
    if (pad & 0x8000) {
        way = vu0_set_x(way, vu0_const_x(0xBF800000));
    } else if (pad & 0x2000) {
        way = vu0_set_x(way, vu0_const_x(0x3F800000));
    }
    if (pad & 0x1000) {
        way = vu0_set_y(way, vu0_const_x(0xBF800000));
    } else if (pad & 0x4000) {
        way = vu0_set_y(way, vu0_const_x(0x3F800000));
    }
    front = unit_of(way);
    chosen = 0;
    if (D_00308B80[player].chosen < 0) {
        chosen = 1;
        x = D_00308B80[player].x;
        y = D_00308B80[player].y;
    } else {
        func_00504550(0x70010 + D_00308B80[player].places[D_00308B80[player].chosen] * 8, &x, &y);
    }
    from = point_at(&x, &y);
    least = 0.0f;
    best = -1;
    for (i = 0; i < 64; i++) {
        if (func_004AB190(i)) {
            f32 far;

            func_00504550(0x70010 + D_00308B80[player].places[i] * 8, &to_x, &to_y);
            to = vu0_sub_xyz(point_at(&to_x, &to_y), from);
            far = length_of(to);
            if (far <= 0.0f && !chosen) {
                continue;
            }
            if (!chosen) {
                f32 part = dot_of(unit_of(to), front);

                if ((u8)is_off(part)) {
                    continue;
                }
                far += miss_of(1.0f, part);
            }
            if (best < 0 || far < least) {
                least = far;
                best = i;
            }
        }
    }
    if (best >= 0) {
        D_00308B80[player].chosen = best;
        return 1;
    }
    return 0;
}
