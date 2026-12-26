/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 unused[0x170];
    u8 *f170;
} ParticleTextureTable;
extern ParticleTextureTable particle_texture_table;
extern u8 D_L00_00222390[8];

extern void moby_joint_world_position_pal(u8 *, s32, void *);
extern s32 rand_below_pal(s32);
extern f32 rand_range_signed_pal(f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);

/* Sparks over the object, or over its owner: a chance of one large flash, two sparks at a jittered point and two
   short streaks aimed back at the middle. */
void moby_spark_crackle_update(u8 *moby)
{
    vu0_q offset, position, jitter, origin, delta;
    u8 *particle;
    f32 duration;
    s32 i;
    vu0_q *start;
    s32 j;

    if (*(u8 **)(moby + 0xB8)) {
        moby_joint_world_position_pal(*(u8 **)(moby + 0xB8), 0, moby + 0x10);
    }
    position = *(vu0_q *)(moby + 0x10);
    start = &position;
    duration = 157500.0f;
    if (rand_below_pal(2)) {
        particle = particle_spawn_fading_ember(start, D_L00_00222390, 4, 6, 0x409020, (s32)rand_range_signed_pal(1.0f, -1.0f),
                                 630000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[2] = particle_texture_table.f170[1];
        }
    }
    offset = vector_random_components_in_range(0.0f, 0.01f);
    jitter = vu0_add_xyz(position, offset);
    for (i = 1; i >= 0; i--) {
        particle = particle_spawn_fading_ember(&jitter, D_L00_00222390, 4, 0x7F, 0x408020, (s32)rand_range_signed_pal(1.0f, -1.0f),
                                 duration * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle) {
            particle[3] = rand_below_pal(2) ? 0x48 : 0x44;
            particle[2] = particle_texture_table.f170[0];
        }
    }
    for (j = 1; j >= 0; j--) {
        vector_random_speed_pal(&origin, 0.025f, 0.15f);
        {
            vu0_q middle = position;
            origin = vu0_add_xyz(origin, middle);
            delta = vu0_sub_xyz(middle, origin);
        }
        delta = vu0_resize_at(&delta, 0.050000004f);
        particle_spawn_ray(&origin, &delta, 12, 1.0f);
    }
}
