/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Vars {
    char _p0[0x134];
    Moby *enemies[32];
    char _p1B4[0x1E4];
    s32 class_2130_count;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q position;
    u8 state;
    char _p21[0x8B];
    Vars *pvars;
    char _pB0[0xC];
    s16 class_id;
};
typedef struct Link {
    s32 f0;
    s32 state;
} Link;

extern vu0_q control_boss_arena_center;
extern Link *moby_get_motion_vars(Moby *);
extern void moby_damage_queue_hit(Moby *, Moby *, f32, s32, vu0_q, vu0_q);

static __inline__ s32 higher(f32 a, f32 b) {
    s32 r = a > b;
    return (u8)r;
}

/* The quadword (0, 0, 0, 1), made from its four words. */
static __inline__ vu0_q unit_w(void) {
    vu0_q xy, zw;
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0, 0x3F800000);
    return vu0_join(xy, zw);
}

// Drops the dead enemies from the moby's list, kills those that fell out of the level, and returns how many are left.
s32 enemy_list_prune(Moby *moby) {
    Vars *pvars = moby->pvars;
    s32 class_2130_count = 0;
    s32 alive_count = 0;
    s32 i;
    Moby **slot = pvars->enemies;

    for (i = 0; i < 32; i++, slot++) {
        Moby *enemy = *slot;

        if (enemy != 0) {
            if (enemy->state == 0xFE) {
                *slot = 0;
            } else if (enemy->state == 0xFD || moby_get_motion_vars(enemy) == 0 ||
                       (moby_get_motion_vars(enemy)->state & 0x100)) {
                *slot = 0;
            } else {
                if (higher(vu0_lane_z(control_boss_arena_center) - 10.0f, vu0_lane_z((*slot)->position))) {
                    moby_damage_queue_hit(*slot, moby, 1000.0f, 0x800, moby->position,
                                  unit_w());
                }
                if (enemy->class_id == 0x2130) {
                    class_2130_count++;
                }
                alive_count++;
            }
        }
    }
    pvars->class_2130_count = class_2130_count;
    return alive_count;
}
