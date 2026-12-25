/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x[8];
    f32 y[8];
    u8 pad40[0x40];
    u16 kind[8];
    u8 pad90;
    u8 count;
} CellList;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Angles;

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
} TacticalCell;

extern TacticalCell D_0024F120[];
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 func_0048D060(vu0_q *, s32);
extern f32 func_L01_0056EA38(f32, f32, Weights *);
extern s32 func_L01_00573938(u16, f32 *, vu0_q *, s32);

/* The length of a vector in the xy plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The distance of two points in the xy plane. */
static __inline__ f32 distance_between(const vu0_q *a, const vu0_q *b) {
    vu0_q to = *b;
    vu0_q v = *a;

    v = vu0_sub_xyz(v, to);
    return length_xy(v);
}

/* A vector of three lanes and a zero w. */
static __inline__ vu0_q vec3(const f32 *x, f32 y, f32 z) {
    vu0_q xy = vu0_load_pair_field(*x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* Moves a point to a height. */
static __inline__ void set_height(vu0_q *point, const f32 *z) {
    *point = vu0_set_z(*point, vu0_load_x(*z));
}

static __inline__ s32 over(f32 value, f32 limit) {
    return limit < value;
}

/* Picks the best point among a list of tactical map cells, scoring each by the list's value, its
   distances to the two positions, the angles to them and its damage counters. Returns 1 and
   writes the point when one scores above zero. */
s32 func_L01_0056EE18(vu0_q from, CellList *list, vu0_q at, const vu0_q *facing_angles, vu0_q *out, Weights *weights) {
    union {
        vu0_q q;
        Angles a;
    } held;
    Angles *facing = &held.a;
    f32 best;
    vu0_q spot;
    s32 i;

    held.q = *facing_angles;

    if (list == 0) {
        return 0;
    }
    best = 0.0f;
    for (i = 0; i < list->count; i++) {
        TacticalCell *cell = &D_0024F120[list->kind[i]];
        f32 damage;
        vu0_q point;
        f32 there, away, turn, aside, score;

        if ((f32)cell->fE > 102.4f) {
            continue;
        }
        if ((f32)cell->f18 > 102.4f) {
            continue;
        }
        point = vu0_set_xyz(point, vec3(&list->x[i], list->y[i], vu0_lane_z(at)));
        func_L01_00573938(list->kind[i], &damage, &at, 0);
        there = distance_between(&at, &point);
        away = distance_between(&from, &point);
        turn = math_atan2(vec_x(point) - vec_x(at), vec_y(point) - vec_y(at));
        aside = math_atan2(vec_x(from) - vec_x(at), vec_y(from) - vec_y(at));
        away = away < weights->f14 ? away : weights->f14;
        there = there < weights->fC ? there : weights->fC;
        score = weights->f8 * damage * 0.0078125f;
        score += weights->f18 * away / weights->f14;
        score += weights->f10 * there / weights->fC;
        turn = angle_sub(turn, facing->z);
        score += func_L01_0056EA38(angle_sub(aside, facing->z), turn, weights);
        if ((u8)over(distance_between(&point, &from), weights->f1C)) {
            score += weights->f20 * (f32)cell->fC * 0.0009765625f;
        }
        if (best < score) {
            set_height(&point, &cell->f1C);
            if (weights->f25 && func_0048D060(&at, 0) != func_0048D060(&point, 0)) {
                continue;
            }
            if (weights->f26 && fabs_asm(vu0_lane_z(at) - vec_z(point)) > 10.0f) {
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
