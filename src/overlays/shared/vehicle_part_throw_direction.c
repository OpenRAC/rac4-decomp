/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern void moby_joint_get_scaled_position(Moby *, s32, vu0_q *);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);

typedef struct {
    vu0_q q;
} Vector;

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The direction of a shot with a random spread across the object's axis and a random speed in w. */
vu0_q vehicle_part_throw_direction(Moby *moby, s32 index) {
    Vector direction, spread;
    vu0_q up;

    moby_joint_get_scaled_position(moby, index, &direction.q);
    vu0_normalize(&direction.q);
    vector_random_speed(&spread.q, 0.0f, 0.2f);
    up = moby->basis[2];
    direction.q = vu0_add_xyz(direction.q, vu0_sub_xyz(spread.q, vu0_scale_xyz(up, vu0_float_x(dot(spread.q, up)))));
    {
        f32 speed = rand_range(0.05f, 0.25f);

        direction.q = vu0_set_w(direction.q, vu0_w_float(speed));
        return direction.q;
    }
}
