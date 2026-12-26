/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *model;
    u8 pad28[8];
    u8 alpha;
    u8 mode;
    s16 range;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    struct {
        s32 from;
        s32 to;
    } *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q axes[3];
    u8 padF0[0x10];
} Moby;

extern Moby *moby_array;
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(v, v)), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Spawns the beam between two objects, a little above them, stretched to the distance between them. */
Moby *fading_barrier_spawn_beam(Moby *moby) {
    Moby *beam = moby_spawn(0x20BA, 0);

    if (beam != 0) {
        Moby *from = &moby_array[moby->vars->from];
        Moby *to = &moby_array[moby->vars->to];
        f32 distance;

        beam->mode = 0;
        beam->range = 0x40;
        beam->owner = moby;
        beam->alpha = 0;
        beam->flags |= 0x107;
        beam->position = vu0_scale_xyz(vu0_add_xyz(from->position, to->position), vu0_const_x(0x3F000000));
        beam->position = vu0_add_z(beam->position, vu0_const_x(0x3E4CCCCD));
        {
            vu0_q at = from->position;

            beam->axes[2] = vu0_sub_xyz(to->position, at);
        }
        vu0_normalize(&beam->axes[2]);
        {
            vu0_q xy = vu0_pair_const_q(0, 0);

            beam->axes[0] = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
        }
        {
            vu0_q *axes = beam->axes;

            beam->axes[1] = cross(axes[2], axes[0]);
            vu0_normalize(&beam->axes[1]);
        }
        {
            vu0_q *axes = beam->axes;

            beam->axes[0] = cross(axes[1], axes[2]);
            vu0_normalize(&beam->axes[0]);
        }
        {
            vu0_q at = from->position;

            distance = length_xy(vu0_sub_xyz(to->position, at)) - 2.7f;
        }
        if (distance < 10.0f) {
            beam->scale = beam->model->size * 10.0f;
            beam->axes[2] = scaled(beam->axes[2], distance / 10.0f);
        } else {
            beam->scale = beam->model->size * distance;
            beam->axes[1] = scaled(beam->axes[1], 10.0f / distance);
        }
        moby_update_bounds(beam);
    }
    return beam;
}
