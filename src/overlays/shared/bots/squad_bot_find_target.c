/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68;
    u8 state_type;
    u8 pad6A[0x42];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad0[0x6BC];
    s32 *order;
    u8 pad6C0[4];
    Moby *target;
} Vars;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Info;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Hero;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    s32 on;
} WordFlag;

extern Info *moby_get_target_info(Moby *);
extern Moby *D_0028D220[];
extern Hero *current_hero;

/* The squared distance of two points. */
static __inline__ f32 squared(const vu0_q *v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*v, *v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 distance_squared(vu0_q from, vu0_q to) {
    vu0_q offset = vu0_sub_xyz(from, to);

    return squared(&offset);
}
/* The z of a vector. */
static __inline__ f32 height_of(const vu0_q *v) {
    return vu0_lane_z(*v);
}

/* Reads the byte at the address. */
static __inline__ u8 is_taken(const u8 *taken) {
    return *taken;
}

/* Reads the moby pointer at the address. */
static __inline__ Moby *held(Moby *const *mine) {
    return *mine;
}

/* Tells whether a target is nearer than the closest, within the limit of the hero and level with the place. */
static __inline__ u8 in_reach(const f32 distance, const f32 *closest, const f32 *limit, vu0_q position, const Moby *target) {
    Flag result;

    result.on = 0;

    if (distance < *closest && distance_squared(target->pos, current_hero->pos) < *limit && fabs_asm(vec_z(position) - height_of(&target->pos)) < 2.5f) {
        result.on = 1;
    }
    return result.on;
}

/* Returns the moby's locked target, or else the closest targetable moby within range of the position and the hero. */
Moby *squad_bot_find_target(Moby *moby, vu0_q position) {
    Vars *vars = moby->vars;
    f32 limit;
    f32 closest;
    f32 distance;
    Moby *best;
    Moby *target;
    s32 i;
    Info *info;

    if (vars->target != 0 && vars->order != 0 && *vars->order == 7) {
        return vars->target;
    }
    limit = 64.0f;
    best = 0;
    if (moby->state_type == 2) {
        limit = 144.0f;
    }
    closest = limit;
    for (i = 0, target = D_0028D220[0]; target != 0; target = D_0028D220[++i]) {
        if (is_taken(&target->state) == 0xFE) {
            continue;
        }
        if (is_taken(&target->state) == 0xFD) {
            continue;
        }
        info = moby_get_target_info(target);
        if (info == 0 || info->f8 != 1) {
            continue;
        }
        if (is_taken(&target->f67) && target != held(&vars->target)) {
            continue;
        }
        distance = distance_squared(position, target->pos);
        if (in_reach(distance, &closest, &limit, position, target)) {
            closest = distance;
            best = target;
        }
    }
    return best;
}
