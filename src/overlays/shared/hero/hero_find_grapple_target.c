/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *grapple_targets[];
extern f32 auto_aim_score_target(u8 *, u8 *, f32, f32, f32, f32, s32 *);
extern s32 cuboid_contains_point(void *, s32, s32);
extern s32 coll_test_line(void *, void *, s32, s32, s32);

/* Returns the distance between two points in x, y and z. */
static __inline__ f32 distance3(const vu0_q *a, const vu0_q *b, vu0_q *saved) {
    vu0_q d = vu0_sub_xyz(*a, *b);

    vu0_q sq = vu0_reduce_xyz(vu0_mul(d, d), vu0_ones());

    return vec_x(vu0_sqrt_into(sq, saved, sq));
}

static __inline__ f32 distance2(const vu0_q *a, const vu0_q *b, vu0_q *saved) {
    vu0_q d = vu0_sub_xyz(*a, *b);

    vu0_q sq = vu0_sum_xy(vu0_mul(d, d));

    return vec_x(vu0_sqrt_into(sq, saved, sq));
}

/* Picks the best grapple node in reach of the hero and checks the line to it is clear.
   Returns whether a node was found. */
s32 hero_find_grapple_target(u8 *hero) {
    vu0_q saved[2];
    s32 rejected[4];
    u8 *best;
    u8 *moby;
    u8 *vars;
    f32 best_score;
    f32 distance;
    f32 cone;
    f32 rise;
    f32 range;
    f32 score;
    f32 aim;
    s32 i;

    if (*(s32 *)(hero + 0x25D4) == 0xD) {
        return *(s32 *)(hero + 0x1EA8);
    }
    *(s32 *)(hero + 0x1EA8) = 0;
    if (*(s16 *)(hero + 0x3AA) != 0) {
        return 0;
    }
    best_score = 100000000.0f;
    best = 0;
    for (i = 0; i < 32; i++) {
        moby = grapple_targets[i];
        if (moby == 0) {
            break;
        }
        if (*(u16 *)(moby + 0x34) & 1) {
            continue;
        }
        if (!(*(u16 *)(moby + 0x34) & 0x1000)) {
            continue;
        }
        vars = *(u8 **)(moby + 0xAC);
        if (*(s32 *)vars != 0) {
            continue;
        }
        distance = distance3((vu0_q *)(hero + 0xA0), (vu0_q *)(moby + 0x10), saved);
        if (*(f32 *)(vars + 0x20) != 0.0f && *(f32 *)(vars + 0x20) < distance) {
            continue;
        }
        if (30.0f < distance) {
            continue;
        }
        cone = 0.52359879f;
        rise = -1.0f;
        if (*(s32 *)(hero + 0x25CC) == 1 || *(s32 *)(hero + 0x25CC) == 0x1D) {
            rise = 0.08726646f;
            cone = rise;
        }
        aim = *(f32 *)(hero + 0xB8);
        range = 30.0f;
        if (*(f32 *)(vars + 0x20) != 0.0f) {
            range = *(f32 *)(vars + 0x20);
        }
        score = auto_aim_score_target(hero, moby, aim, range, cone, rise, rejected);
        if (rejected[0] != 0) {
            continue;
        }
        if (distance2((vu0_q *)(hero + 0xA0), (vu0_q *)(moby + 0x10), saved) < 4.0f) {
            continue;
        }
        if (*(moby + 0x31) == 0) {
            score += 10.0f;
        }
        if (*(s32 *)(vars + 0x1C) >= 0 &&
            cuboid_contains_point(hero + 0xA0, *(s32 *)(vars + 0x1C), 0) != 0) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best = moby;
        }
    }
    if (best != 0) {
        vu0_q ray[2];
        u8 *best_vars;

        ray[0] = *(vu0_q *)(hero + 0xA0);
        *(u8 **)(hero + 0x1EA4) = best;
        ray[0] = vu0_add_z_lit(ray[0], 0.5f);
        ray[1] = *(vu0_q *)(best + 0x10);
        best_vars = *(u8 **)(best + 0xAC);
        *(s32 *)(hero + 0x1EB8) = *(s32 *)(best_vars + 0x8);
        *(f32 *)(hero + 0x1EC0) = *(f32 *)(best_vars + 0x4);
        *(f32 *)(hero + 0x1EC4) = best_score;
        if (coll_test_line(&ray[0], &ray[1], 2, 0, 0) == 0) {
            *(s32 *)(hero + 0x1EA8) = 1;
        }
    }
    return *(s32 *)(hero + 0x1EA8);
}
