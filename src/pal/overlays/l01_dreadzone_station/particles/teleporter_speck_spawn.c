/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void add_to_z(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

static __inline__ f32 lane_x(const vu0_q *v) {
    return vu0_lane_x(*v);
}

static __inline__ f32 lane_y(const vu0_q *v) {
    return vu0_lane_y(*v);
}

static __inline__ s32 both_below_x(const vu0_q *a, const vu0_q *b) {
    s32 r = 0;

    if (lane_x(a) < 0.0f && vec_x(*b) < 0.0f) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 both_below_y(const vu0_q *a, const vu0_q *b) {
    s32 r = 0;

    if (lane_y(a) < 0.0f && lane_y(b) < 0.0f) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 both_above_x(const vu0_q *a, const vu0_q *b) {
    s32 r = 0;

    if (lane_x(a) > 0.0f && lane_x(b) > 0.0f) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 both_above_y(const vu0_q *a, const vu0_q *b) {
    s32 r = 0;

    if (lane_y(a) > 0.0f && lane_y(b) > 0.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Spawns a speck at a random place round an object. It drifts slowly, and never further out: a velocity that points away
 * from the axis is turned round. position and velocity are read before they are set, as on the disc: only their w is left. */
void teleporter_speck_spawn(u8 *moby, f32 scale) {
    f32 turn[2];
    vu0_q position;
    vu0_q velocity;
    f32 radius;
    s32 vf15;

    rand_range_pal(0.1f, 0.2f);
    radius = rand_range_pal(scale * 0.1f, scale * 0.5f);
    vu0_sin_cos(rand_range_pal(0.0f, 6.2831855f), turn, vf15);
    position = vu0_set_xyz(position, vu0_join(vu0_quad_floats(turn[1] * radius, turn[0] * radius), vu0_pair_const(0, 0)));
    add_to_z(&position, rand_range_pal(scale * 0.35f, scale * 1.5f));
    set_x(&velocity, rand_range_pal(-0.02f, 0.02f));
    set_y(&velocity, rand_range_pal(-0.02f, 0.02f));
    set_z(&velocity, rand_range_pal(-0.02f, 0.05f));
    if (both_below_x(&position, &velocity)) {
        set_x(&velocity, -vec_x(velocity));
    }
    if (both_below_y(&position, &velocity)) {
        set_y(&velocity, -vec_y(velocity));
    }
    if (both_above_x(&position, &velocity)) {
        set_x(&velocity, -vec_x(velocity));
    }
    if (both_above_y(&position, &velocity)) {
        set_y(&velocity, -vec_y(velocity));
    }
    position = vu0_add_xyz(position, *(vu0_q *)(moby + 0x10));
    rand_below_pal(16);
    rand_below_pal(2);
    func_L00_0061AB40(&position, &velocity, 25, 0x50FFFF, 1, 0x30, 0, 42000.0f, 420000.0f, 0.001f, 14);
}
