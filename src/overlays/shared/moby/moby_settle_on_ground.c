/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xAC];
    u8 resting;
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
extern s32 game_frame_count[2];
extern vu0_q collision_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* The vector v scaled to length 1; a zero vector stays zero. */
static __inline__ void set_unit(vu0_q *unit, vu0_q v) {
    s32 acc;

    *unit = v;
    vu0_normalize_sum(unit, vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_unit(&r, v);
    return r;
}

/* The square of a vector's length. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether two positions are more than 0.01 apart. */
static __inline__ s32 apart(vu0_q a, vu0_q b) {
    s32 r = 1;

    if (!(length_squared(vu0_sub_xyz(a, b)) > 0.0001f)) {
        r = 0;
    }
    return (s16)r;
}

/* True in one frame of n, another frame for each object. */
static __inline__ s32 every(Moby *moby, s32 n) {
    return (moby - moby_array + game_frame_count[0]) % n == 0;
}

/* Lets an object sink to the ground below it; returns 1 while it moves, 0 when it rests. */
s32 moby_settle_on_ground(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q top, bottom, up;

    if (vars->resting) {
        if (every(moby, 45)) {
            vars->resting = 0;
        }
        if (vars->resting) {
            return 0;
        }
    }
    up = unit_of(moby->up);
    top = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x3DCCCCCD)));
    bottom = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x3F800000)));
    if (!coll_test_line(&top, &bottom, 2, 0, 0) || apart(moby->position, collision_hit_point[0])) {
        bottom = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x40400000)));
        if (coll_test_line(&top, &bottom, 2, 0, 0)) {
            moby->position = vector_lerp(moby->position, collision_hit_point[0], 0.4f);
        } else {
            moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0xBD4CCCCE)));
        }
        return 1;
    }
    vars->resting = 1;
    return 0;
}
