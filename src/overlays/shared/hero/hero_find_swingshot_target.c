/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Vars {
    u8 pad0[0x1C];
    s32 cuboid;
    f32 range;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 drawn;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x76];
    Vars *vars;
} Moby;

typedef struct Hero {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x230];
    s32 f2EC;
    u8 pad2F0[0xBA];
    s16 swingshot_block_timer;
    u8 pad3AC[0x1B24];
    Moby *swing_target;
    u8 pad1ED4[4];
    f32 swing_score;
    u8 pad1EDC[2];
    u8 swing_found;
    u8 pad1EDF[0x6ED];
    s32 state;
    u8 pad25D0[0x8FE];
    u8 crouch_throwing;
    u8 pad2ECF[0x21];
    Moby *own_moby;
} Hero;

extern Moby *swingshot_targets[];
extern f32 auto_aim_score_target(Hero *, Moby *, f32, f32, f32, f32, s32 *);
extern s32 cuboid_contains_point(vu0_q *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q *saved) {
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Picks the best swingshot node in reach of the hero, within 16 units or the node's own range, and stores it with its score; the found
 * flag is set only when the line to it is clear. wide opens the angles in which a node counts. */
void hero_find_swingshot_target(Hero *hero, s32 wide) {
    vu0_q saved[1];
    s32 rejected[4];
    Moby *best;
    f32 best_score;
    s32 i;

    hero->swing_found = 0;
    if (hero->swingshot_block_timer != 0) {
        return;
    }
    best_score = 100000000.0f;
    best = 0;
    for (i = 0; i < 32; i++) {
        Moby *moby = swingshot_targets[i];
        Vars *vars;
        vu0_q offset;
        f32 distance, cone, rise, aim, range, score;

        if (moby == 0) {
            break;
        }
        vars = moby->vars;
        if (moby->flags & 1) {
            continue;
        }
        if (!(moby->flags & 0x1000)) {
            continue;
        }
        if (vec_z(hero->position) - vec_z(moby->position) > 6.0f) {
            continue;
        }
        offset = vu0_sub_xyz(hero->position, moby->position);
        distance = dot(offset, offset, saved);
        if (vars->range != 0.0f && vars->range * vars->range < distance) {
            continue;
        }
        if (256.0f < distance) {
            continue;
        }
        cone = 0.7853982f;
        if (hero->state == 0x2C || wide) {
            cone = 1.483529806f;
        }
        rise = 0.7853982f;
        if (hero->state == 0x2C || wide) {
            rise = 1.483529806f;
        }
        if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0) {
            rise = 0.08726646f;
            cone = rise;
        }
        aim = hero->yaw;
        range = 16.0f;
        if (vars->range != 0.0f) {
            range = vars->range;
        }
        score = auto_aim_score_target(hero, moby, aim, range, cone, rise, rejected);
        if (rejected[0] != 0) {
            continue;
        }
        if (moby->drawn == 0) {
            score += 10.0f;
        }
        if (vars->cuboid >= 0 && cuboid_contains_point(&hero->position, vars->cuboid, 0) != 0) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best = moby;
        }
    }
    hero->swing_target = best;
    if (best != 0) {
        vu0_q ray[2];

        ray[0] = hero->position;
        ray[0] = vu0_add_z(ray[0], vu0_const_x(0x3F000000));
        ray[1] = best->position;
        if (coll_test_line(&ray[0], &ray[1], 2, best, 0) != 0) {
            return;
        }
        if (hero->f2EC != 0) {
            ray[1] = vu0_copy_z(ray[1], ray[0]);
            if (coll_test_line(&ray[0], &ray[1], 4, hero->own_moby, 0) != 0) {
                return;
            }
        }
        hero->swing_score = best_score;
        hero->swing_found = 1;
    }
}
