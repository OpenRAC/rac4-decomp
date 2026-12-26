/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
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
        u8 pad0[0x10];
        s32 target;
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

/* Spawns the beam between an object and its target, stretched to the distance between them. */
Moby *proximity_link_spawn_beam_l06(Moby *moby) {
    Moby *beam = moby_spawn(0x20BA, 0);

    if (beam != 0) {
        Moby *target = &moby_array[moby->vars->target];
        f32 distance, limit;

        beam->flags |= 0x107;
        beam->mode = 0;
        beam->range = 0;
        beam->alpha = 0;
        beam->owner = moby;
        beam->position = vu0_scale_xyz(vu0_add_xyz(moby->position, target->position), vu0_const_x(0x3F000000));
        beam->axes[1] = vu0_sub_xyz(target->position, moby->position);
        beam->axes[1] = vu0_set_z(beam->axes[1], vu0_const_x(0));
        vu0_normalize(&beam->axes[1]);
        {
            vu0_q xy = vu0_pair_const_q(0, 0);

            beam->axes[2] = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
        }
        {
            vu0_q *axes = beam->axes;

            axes[0] = cross(axes[1], axes[2]);
            vu0_normalize(&axes[0]);
        }
        {
            vu0_q at = target->position;

            limit = 11.0f;
            distance = length_xy(vu0_sub_xyz(moby->position, at));
        }
        if (limit < distance) {
            beam->scale = beam->model->size * distance;
            beam->axes[2] = scaled(beam->axes[2], limit / distance);
        } else {
            beam->scale = beam->model->size * limit;
            beam->axes[1] = scaled(beam->axes[1], distance / limit);
        }
        moby_update_bounds(beam);
    }
    return beam;
}
