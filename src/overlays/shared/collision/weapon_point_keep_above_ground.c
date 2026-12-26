/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x248];
    s16 f2F8;
    u8 pad2FA[0x2BF6];
    Moby *moby;
} Player;

/* Returns 1 when a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}

/* Lifts a held object's position out of the ground: along the player's up axis on a wall or ceiling, else in z. */
void weapon_point_keep_above_ground(vu0_q *position, Player *hero) {
    if (hero->f2F8 != 0) {
        vu0_q saved[1];
        vu0_q up = hero->moby->up_direction;
        f32 depth;

        saved[0] = vu0_reduce_scheduled_xyz(vu0_mul(vu0_sub_xyz(*position, hero->position), up), vu0_ones());
        depth = vu0_read_x(saved[0]);
        if (depth < 0.0f) {
            vu0_q push = vu0_resize_at(&up, -depth + 0.2f);

            *position = vu0_add_xyz(*position, push);
        }
    } else {
        f32 floor = vu0_load_f((f32 *)&hero->position + 2) + 0.2f;

        if (below(vec_z(*position), floor)) {
            *position = vu0_set_z(*position, vu0_float_x(floor));
        }
    }
}
