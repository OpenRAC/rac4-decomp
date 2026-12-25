/* Not matching yet: BYTES 58/1076 (17 words differ) (tools/try_func.py func_L01_0056EE18 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x[8];
    f32 y[8];
    u8 pad40[0x40];
    u16 kind[8];
    u8 pad90;
    u8 count;
} Targets;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Angles;

typedef struct {
    f32 x;
    u8 pad4[0x1C];
    f32 y;
} Column;

typedef struct {
    u8 pad0[8];
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 pad24;
    u8 f25;
    u8 f26;
} Weights;

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[2];
    f32 f1C;
    u8 pad20[0x10];
} Entry;

extern Entry D_0024F120[];
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern s32 func_0048D060(vu0_q *, s32);
extern f32 func_L01_0056EA38(f32, f32, Weights *);
extern s32 func_L01_00573938(u16, f32 *, vu0_q *, s32);

/* The length of a vector in the xy plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 distance_to(vu0_q a, const vu0_q *b) {
    return length_xy(vu0_sub_xyz(a, *b));
}

/* The distance in the xy plane from a point in memory. */
static __inline__ f32 distance_from(const vu0_q *a, vu0_q b) {
    vu0_q v = *a;

    v = vu0_sub_xyz(v, b);
    return length_xy(v);
}

/* The z lane of a vector in memory. */
static __inline__ f32 lane_z(vu0_q v) {
    f32 r;
    vu0_q a;

    __asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
    return r;
}

/* A vector of three lanes and a zero w. */
static __inline__ vu0_q vec3(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_pair_mixed(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* Moves a point to a height. */
static __inline__ void set_height(vu0_q *point, const f32 *z) {
    *point = vu0_set_z(*point, vu0_load_x(*z));
}

static __inline__ s32 over(f32 value, f32 limit) {
    return limit < value;
}

/* Finds the best of a list of target points for a weapon: near, in front of it and worth the damage. The upper
 * word of point is read before it is set, as on the disc. Returns 0 when no target is worth a shot. */
s32 func_L01_0056EE18(vu0_q from, Targets *targets, vu0_q at, Angles angles, vu0_q *out, Weights *weights) {
    f32 best;
    vu0_q spot;
    s32 i;

    if (targets == 0) {
        return 0;
    }
    best = 0.0f;
    for (i = 0; i < targets->count; i++) {
        Entry *entry = &D_0024F120[targets->kind[i]];
        f32 damage;
        vu0_q point;
        f32 there, away, turn, aside, score;

        if ((f32)entry->fE > 102.4f) {
            continue;
        }
        if ((f32)entry->f18 > 102.4f) {
            continue;
        }
        point = vu0_set_xyz(point, vec3(targets->x[i], targets->y[i], lane_z(at)));
        func_L01_00573938(targets->kind[i], &damage, &at, 0);
        there = length_xy(vu0_sub_xyz(at, point));
        away = distance_from(&from, point);
        turn = func_004539F0(vec_x(point) - vec_x(at), vec_y(point) - vec_y(at));
        aside = func_004539F0(vec_x(from) - vec_x(at), vec_y(from) - vec_y(at));
        away = away < weights->f14 ? away : weights->f14;
        there = there < weights->fC ? there : weights->fC;
        score = weights->f8 * damage * 0.0078125f;
        score += weights->f18 * away / weights->f14;
        score += weights->f10 * there / weights->fC;
        turn = func_00453B58(turn, angles.z);
        score += func_L01_0056EA38(func_00453B58(aside, angles.z), turn, weights);
        if ((u8)over(distance_to(point, &from), weights->f1C)) {
            score += weights->f20 * (f32)entry->fC * 0.0009765625f;
        }
        if (best < score) {
            set_height(&point, &entry->f1C);
            if (weights->f25 && func_0048D060(&at, 0) != func_0048D060(&point, 0)) {
                continue;
            }
            if (weights->f26 && fabs_asm(lane_z(at) - vec_z(point)) > 10.0f) {
                continue;
            }
            best = score;
            spot = point;
        }
    }
    if (best > 0.0f) {
        *out = spot;
        return 1;
    }
    return 0;
}
