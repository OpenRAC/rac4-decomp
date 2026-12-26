/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xAC];
    u8 settled;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q up;
    u8 padF0[0x10];
} Moby;

extern Moby *moby_array;
extern s32 game_frame_count;
extern vu0_q collision_hit_point[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    *p = v;
    vu0_normalize_sum(p, vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()));
    return r;
}

static __inline__ f32 distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

/* Lets an object sink onto the ground below it. Returns whether it still moves; one that rests is only looked at
   again every 45 frames. */
s32 moby_settle_on_ground(Moby *moby) {
    vu0_q start, end, up;
    Vars *vars = moby->vars;

    if (vars->settled) {
        if (((moby - moby_array) + game_frame_count) % 45 == 0) {
            vars->settled = 0;
        }
        if (vars->settled) {
            return 0;
        }
    }
    up = unit_of(moby->up);
    start = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(0.1f)));
    end = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(1.0f)));
    if (!coll_test_line(&start, &end, 2, 0, 0) || (s8)less(0.0001f, distance_sq(moby->position, collision_hit_point[0]))) {
        end = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(3.0f)));
        if (coll_test_line(&start, &end, 2, 0, 0)) {
            moby->position = vector_lerp(moby->position, collision_hit_point[0], 0.4f);
        } else {
            moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(-0.05f * 1.2f)));
        }
        return 1;
    }
    vars->settled = 1;
    return 0;
}
