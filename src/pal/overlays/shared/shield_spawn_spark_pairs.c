/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "pal/effect_00493E80.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_00223220;
extern f32 rand_range_pal(f32 low, f32 high);
extern s32 rand_below_pal(s32 limit);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);

/* Spawn eight pairs at jittered positions, keeping the input W lane. */
void shield_spawn_spark_pairs(const vu0_q *origin, u32 color)
{
    s32 i;

    for (i = 7; i >= 0; i--) {
        f32 size = rand_range_pal(1.0f, 6.0f);
        s32 side = rand_below_pal(2);
        f32 speed, angleA, angleB;
        vu0_q direction, position, offset;
        u8 *particle;
        f32 zero = 0.0f;
        f32 jitter = 0.1f;
        f32 speedScale = 0.0200000014f;

        /* Map the random bit to opposite signs for the pair. */
        if (side == 0) {
            side--;
        }

        speed = rand_range_pal(0.5f, 6.0f) * speedScale;
        angleA = rand_angle_pal();
        angleB = rand_angle_pal();
        direction = vector_from_angles_pal(&D_00223220, speed, angleA, angleB);

        position = *origin;
        offset = vector_random_components_in_range(zero, jitter);
        position = vu0_add_xyz(position, offset);

        particle = particle_spawn_flat_ring(&position, 17, size * jitter, size,
                                 color | 0x7F000000, 0, side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }

        particle = particle_spawn_flat_ring(&position, 17, size * 0.04f, size * 0.4f,
                                 0x7F7F7F7F, 1, -side, direction, zero, 1);
        if (particle) {
            particle[0x09] = 0x74;
        }
    }
}
