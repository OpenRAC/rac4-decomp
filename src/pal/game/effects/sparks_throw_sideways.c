/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 particle_spawn_streak(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a point. */
static __inline__ void move(vu0_q *point, const vu0_q *offset)
{
    *point = vu0_add_xyz(*point, *offset);
}

/* Turns a vector around. */
static __inline__ void negate(vu0_q *v)
{
    *v = vu0_neg_xyz(*v);
}

/* Converts 60 Hz frames to 50 Hz ones. */
static __inline__ u8 frames(s32 n)
{
    return (n * 5 + 2) / 6;
}

/* Throws five to ten sparks from a point to the side that a direction points to. */
void sparks_throw_sideways(s32 unused, vu0_q position, vu0_q direction)
{
    s32 count = rand_int_pal(5, 10);
    s32 i;
    vu0_q base, start, velocity;

    base = vu0_scale_xyz(direction, vu0_float_x(rand_range_pal(10.0f, 15.0f) * 0.020000001f));
    base = vu0_add_z(base, vu0_const_x(0x3DB851EC));
    for (i = 0; i < count; i++) {
        f32 x = rand_range_pal(-7.0f, 7.0f) * 0.020000001f;
        f32 y = rand_range_pal(-7.0f, 7.0f) * 0.020000001f;
        f32 z = rand_range_pal(-7.0f, 7.0f) * 0.020000001f;
        vu0_q offset = pcpyld_asm(vu0_z_float_q(z), vu0_xy_mixed(x, y));

        if (dot(offset, direction) > 0.0f) {
            negate(&offset);
        }
        velocity = vu0_add_xyz(base, offset);
        vector_random_speed_pal(&start, 0.0f, 0.1f);
        move(&start, &position);
        particle_spawn_streak(&start, &velocity, frames(rand_int_pal(30, 60)), 0x804065FF, 1, 0.0072000003f, 0.0f);
    }
}
