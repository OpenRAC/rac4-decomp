/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
    f32 threat_weight;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 min_origin_distance;
    f32 kind_4_weight;
    u8 pad24;
    u8 require_same_area;
    u8 require_same_height;
} Weights;

typedef struct {
    u8 pad0[0xC];
    u16 kind_4_value;
    u16 kind_5_value;
    u8 pad10[8];
    u16 kind_6_value;
    u8 pad1A[2];
    f32 height;
    u8 pad20[0x10];
} TacticalCell;

extern TacticalCell tactical_cells[];
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 nav_graph_find_area(vu0_q *, s32);
extern f32 angle_arc_cost(f32, f32, Weights *);
extern s32 tactical_cell_get_mark_level(u16, f32 *, vu0_q *, s32);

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
s32 cell_list_pick_best(vu0_q from, CellList *list, vu0_q at, const vu0_q *facing_angles, vu0_q *out, Weights *weights) {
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
        TacticalCell *cell = &tactical_cells[list->kind[i]];
        f32 damage;
        vu0_q point;
        f32 there, away, turn, aside, score;

        if ((f32)cell->kind_5_value > 102.4f) {
            continue;
        }
        if ((f32)cell->kind_6_value > 102.4f) {
            continue;
        }
        point = vu0_set_xyz(point, vec3(&list->x[i], list->y[i], vu0_lane_z(at)));
        tactical_cell_get_mark_level(list->kind[i], &damage, &at, 0);
        there = distance_between(&at, &point);
        away = distance_between(&from, &point);
        turn = math_atan2(vec_x(point) - vec_x(at), vec_y(point) - vec_y(at));
        aside = math_atan2(vec_x(from) - vec_x(at), vec_y(from) - vec_y(at));
        away = away < weights->f14 ? away : weights->f14;
        there = there < weights->fC ? there : weights->fC;
        score = weights->threat_weight * damage * 0.0078125f;
        score += weights->f18 * away / weights->f14;
        score += weights->f10 * there / weights->fC;
        turn = angle_sub(turn, facing->z);
        score += angle_arc_cost(angle_sub(aside, facing->z), turn, weights);
        if ((u8)over(distance_between(&point, &from), weights->min_origin_distance)) {
            score += weights->kind_4_weight * (f32)cell->kind_4_value * 0.0009765625f;
        }
        if (best < score) {
            set_height(&point, &cell->height);
            if (weights->require_same_area && nav_graph_find_area(&at, 0) != nav_graph_find_area(&point, 0)) {
                continue;
            }
            if (weights->require_same_height && fabs_asm(vu0_lane_z(at) - vec_z(point)) > 10.0f) {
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
