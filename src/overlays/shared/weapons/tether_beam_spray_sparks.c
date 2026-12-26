/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad000[0x17C];
    u8 *f17C;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;

extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_trail(vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/* The part of a vector along a unit normal. */
static __inline__ vu0_q along(vu0_q normal, vu0_q v) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(normal, v), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_scale_xyz(normal, sum);
}

/* Throws sparks from one object towards another, along the ground of the first one. */
void tether_beam_spray_sparks(Moby *to, Moby *from, s32 count, s32 more, s32 life, f32 size, f32 speed) {
    vu0_q direction, position, velocity;
    s32 i;

    direction = vu0_sub_xyz(to->position, from->position);
    direction = vu0_sub_xyz(direction, along(from->up_direction, direction));
    vu0_normalize(&direction);
    for (i = 0; i < count || (more >= 0 && rand_below(10) == 0); i++) {
        vu0_q way, aim;
        u8 *particle;

        vector_random_speed(&position, 0.0f, 0.4f);
        position = vu0_add_xyz(position, from->position);
        vector_random_speed(&velocity, 0.0f, 0.5f);
        aim = direction;
        way = vu0_add_xyz(velocity, aim);
        velocity = vu0_scale_xyz(way, vu0_float_x(rand_range(speed * 0.2f, speed * 1.25f) * 0.016666668f));
        particle = particle_spawn_trail(&position, &velocity, 0.025f, 1.0f, size, 1.0f, rand_int(life - 5, life + 5),
                                     0x7F0050FF, 0x500050FF, 15, 0);
        if (particle != 0) {
            particle[2] = *particle_texture_table.f17C;
        }
    }
}
