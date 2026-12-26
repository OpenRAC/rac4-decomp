/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x150 - 0xB0];
    vu0_q f150;
    u8 pad160[0x1B0 - 0x160];
    f32 speed;
    u8 pad1B4[0x2E0 - 0x1B4];
    f32 water_height;
    u8 pad2E4[0x25C4 - 0x2E4];
    f32 time_scale;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Moby *moby;
} Hero;

extern f32 seconds_per_frame;
extern f32 rand_range(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void particle_spawn_warm_spark(vu0_q *, vu0_q *, f32);
extern void particle_spawn_over_floor(vu0_q *, vu0_q *, f32, f32, s32);

static __inline__ void move(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_add_xyz(*v, vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z)));
}

static __inline__ void scale(vu0_q *v, vu0_q by) {
    *v = vu0_scale_xyz(*v, by);
}

static __inline__ s32 is_below(f32 z, vu0_q v) {
    s32 below = z < vec_z(v);

    return (u8)below;
}

static __inline__ void raise_to(vu0_q *v, f32 z) {
    if (is_below(z, *v)) {
        *v = vu0_set_z(*v, vu0_float_x(z));
    }
}

/* Spawns a number of particles around a hero, or at points of his moby, with a share of his velocity and a random change to it. */
void hero_spawn_particle_burst(Hero *hero, s32 count, s32 source, s32 sparks) {
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 0; i < count; i++) {
        if (source == 0) {
            f32 x = rand_range(-0.1f, 0.1f);
            f32 y = rand_range(-0.1f, 0.1f);
            f32 z = rand_range(-0.5f, 0.1f);

            position = vu0_add_xyz(hero->position, vu0_join(vu0_xy_floats(x, y), vu0_z_float(z)));
        } else if (source == 1) {
            if ((i & 1) == 0) {
                moby_joint_world_position(hero->moby, 0, &position);
            } else {
                moby_joint_world_position(hero->moby, 14, &position);
            }
        } else if (source == 2) {
            if ((i & 1) == 0) {
                moby_joint_world_position(hero->moby, 16, &position);
            } else {
                moby_joint_world_position(hero->moby, 15, &position);
            }
        }
        raise_to(&position, hero->water_height);
        velocity = hero->f150;
        if (hero->state == 0x33) {
            scale(&velocity, vu0_lit_x(1.15f));
        } else {
            scale(&velocity, vu0_lit_x(0.7f));
        }
        {
            f32 x = rand_range(-0.4f * seconds_per_frame * hero->time_scale, 0.4f * seconds_per_frame * hero->time_scale);
            f32 y = rand_range(-0.4f * seconds_per_frame * hero->time_scale, 0.4f * seconds_per_frame * hero->time_scale);
            f32 z = rand_range(-seconds_per_frame * hero->time_scale, 0.0f * seconds_per_frame * hero->time_scale);

            move(&velocity, x, y, z);
        }
        if (sparks) {
            vu0_q *basis = hero->moby->basis;

            particle_spawn_warm_spark(&position, basis, hero->speed * rand_range(0.7f, 1.1f));
        } else {
            particle_spawn_over_floor(&position, &velocity, rand_range(4200.0f, 7350.0f), -1.0f, 0x88A0A0A0);
        }
    }
}
