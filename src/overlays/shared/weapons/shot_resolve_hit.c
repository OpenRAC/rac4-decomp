#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x98];
    struct Moby *parent;
} Moby;

typedef struct Type2 {
    u8 pad0[0x10];
    Moby *target;
    u8 pad14[0x1C];
    u128 target_point;
} Type2;

typedef struct TraceResult {
    u8 pad0[0x18];
    Moby *hit_moby;
    u8 pad1C[4];
    u128 hit_position;
} TraceResult;

extern TraceResult collision_hit[];

void shot_update_target_point(Moby *, Type2 *);
static inline Moby *func_root(Moby *p) {
    while (p->parent != NULL) {
        p = p->parent;
    }
    return p;
}

/* Moves the shot to what the last trace hit, or to the hit point, and returns 1. Returns 0 when
   the hit object belongs to the shot's own root parent. */
s32 shot_resolve_hit(Moby *shot, Type2 *vars) {
    u128 point;

    if (collision_hit->hit_moby != NULL) {
        if (shot->parent != NULL && func_root(shot->parent) == func_root(collision_hit->hit_moby)) {
            return 0;
        }
        vars->target = collision_hit->hit_moby;
        shot_update_target_point(shot, vars);
        point = vars->target_point;
    } else {
        point = collision_hit->hit_position;
    }
    shot->position = point;
    return 1;
}
