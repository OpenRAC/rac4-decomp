/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
} Body;

typedef struct {
    u8 pad000[0x170];
    Body *body;
} Hero;

extern vu0_q hoverbike_work_l02[];

/* The length of v's xyz. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Three scalars as a vector; w is left undefined. */
static __inline__ vu0_q vector(f32 x, f32 y, f32 z) {
    vu0_q v;

    return vu0_set_xyz(v, vu0_join(vu0_pair_floats(x, y), vu0_z_and_zero(z)));
}

/* Turns a push into the world, stores it as a body's velocity and keeps its length at most one half. */
void hoverbike_set_world_velocity(s32 unused, Hero *hero, f32 x, f32 y, f32 z) {
    vu0_q push = vector(x, y, z);
    Body *body;
    f32 length;

    push = vu0_turn(push, hoverbike_work_l02);
    body = hero->body;
    body->velocity = push;
    length = length_of(push);
    if (length > 0.50000006f) {
        body->velocity = vu0_scale_xyz(body->velocity, vu0_float_x(0.50000006f / length));
    }
}
