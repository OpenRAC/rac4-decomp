/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x8B];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
    s16 oClass;
} Moby;

typedef struct Vars {
    Moby *target;
    u8 pad04[0xC];
    vu0_q velocity;
} Vars;

typedef struct {
    s32 f0;
    s32 flags;
} ChainTargetInfo;

extern Moby *D_0028CA20[];
extern s32 moby_get_target_flags(Moby *);
extern ChainTargetInfo *moby_get_motion_vars(Moby *);

static __inline__ u8 state_of(Moby *m) {
    return m->state;
}

static __inline__ f32 length2_xy(const vu0_q *v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(*v, *v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}

static __inline__ s32 is_target(Vars *vars, Moby *m) {
    return m == vars->target;
}

static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q way = between(&a, &b);

    return length2_xy(&way);
}

static __inline__ f32 gap_xy(const vu0_q *a, const vu0_q *b) {
    return distance2_xy(*a, *b);
}

/* Returns the nearest suitable moby to a point 8 units ahead of the bolt along its velocity,
   other than the current target and within 48 units (ground plane) of its owner; 0 if none. */
Moby *chain_bolt_find_target(Moby *bolt) {
    Vars *vars = bolt->vars;
    vu0_q ahead;
    vu0_q point;
    s32 i;
    Moby *other;
    Moby *best;
    f32 nearest;
    f32 d;

    ahead = vu0_resize_copy(vars->velocity, 8.0f);
    point = bolt->pos;
    point = vu0_add_xyz(point, ahead);
    best = 0;
    nearest = 1000000.0f;
    for (i = 0; (other = D_0028CA20[i]) != 0; i++) {
        if ((moby_get_target_flags(other) & 0x38) == 0) {
            continue;
        }
        if (is_target(vars, other)) {
            continue;
        }
        if (other == 0 || state_of(other) == 0xFE || state_of(other) == 0xFD) {
            continue;
        }
        if (other->oClass == 0x2722 ||
            (moby_get_motion_vars(other) != 0 && !(moby_get_motion_vars(other)->flags & 0x100))) {
            if (2304.0f < gap_xy(&other->pos, &bolt->owner->pos)) {
                continue;
            }
            d = gap_xy(&other->pos, &point);
            if (d < nearest) {
                best = other;
                nearest = d;
            }
        }
    }
    return best;
}
