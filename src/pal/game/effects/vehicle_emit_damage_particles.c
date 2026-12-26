/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_0042FC88: speeds, gravity and lifetimes converted to 50 Hz frames, and the secondary
   burst lasts two frames instead of three. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q transform;
} EffectOwner;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[6];
    u16 count;
} Particle;

extern u8 *particle_texture_lists[];
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void moby_joint_world_position_pal(EffectOwner *, s32, vu0_q *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void *particle_spawn_falling_puff(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, s32, vu0_q *, u32, s32, f32, f32, f32, f32);

/* Scatter particles around an object and add a secondary burst. */
void vehicle_emit_damage_particles(EffectOwner *owner)
{
    vu0_q position, jitter, velocity, secondary_velocity, secondary_jitter;
    s32 n;
    Particle *particle;

    if (owner == 0)
        return;
    for (n = 0; n < 8; n++) {
        s32 joint = rand_int(0, 12);
        f32 brightness = 32760.0f;
        f32 size;
        f32 gravity;
        u32 color;
        s32 duration;
        Particle *spark;

        moby_joint_world_position_pal(owner, joint, &position);
        size = 70560.0f;
        gravity = -0.000040000003f;
        if ((u32)joint < 2) {
            brightness = 73710.0f;
            size = 158760.0f;
            gravity = -0.000084f;
        }

        vector_random_speed(&jitter, -0.02f, 0.02f);
        position = vu0_add_xyz(position, jitter);
        up_vector_at(&owner->transform, &velocity, 0);
        {
            f32 random = rand_range(0.4f, 1.0f);
            velocity = vu0_scale_f(velocity, random * 0.020000001f);
        }
        if (rand_below(4) != 0)
            color = (u32)rand_int(64, 100) | 0x5F404000;
        else
            color = ((u32)rand_int(150, 100) << 16) | 0x5F002C2C;

        duration = (rand_int(10, 15) * 5 + 2) / 6;
        spark = particle_spawn_falling_puff((s32)&position, (s32)&velocity, duration, color,
                                 1, 0x4F, 0, 0, size, brightness, gravity);
        if (spark != 0)
            spark->texture = particle_texture_lists[91][0];
    }

    {
        const f32 base_scale = 0.4f;
        s32 count;
        f32 size;
        u32 color;
        up_vector_at(&owner->transform, &secondary_velocity, 0);
        {
            f32 random = rand_range(base_scale, 1.0f);
            secondary_velocity = vu0_scale_f(secondary_velocity, random * 0.020000001f);
        }
        vector_random_speed(&secondary_jitter, -0.02f, 0.02f);
        position = vu0_add_xyz(position, secondary_jitter);

        count = rand_below(5) + 1;
        size = rand_range(0.25f, base_scale) * 210000.0f;
        color = (u32)rand_int(64, 80) | 0x00404000;
        particle = particle_spawn_drifting_smoke(&position, count, &secondary_velocity, color, 0,
                                 0.0f, 0.99f, 0.995f, size);
        if (particle != 0) {
            particle->style = (rand_below(2) != 0) ? 0x44 : 0x48;
            particle->count = 2;
        }
    }
}
