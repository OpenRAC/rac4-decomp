/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "pal/particle_table.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern s32 D_00223220;
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* The smaller white particle follows the phase of the orange particle. */
void sparking_lift_throw_sparks_l02(const vu0_q *origin)
{
    vu0_q position, velocity;
    s32 count = rand_int(1, 3);
    s32 i;

    for (i = 0; i < count; i++) {
        f32 speed, angle, pitch, size;
        s32 spin, life;
        u8 phase = 0;
        u8 *particle;
        vu0_q offset;

        position = *origin;
        offset = vector_random_in_box(0.3f);
        position = vu0_add_xyz(position, offset);
        speed = rand_range(3.0f, 5.5f) * 0.0200000014f;
        angle = rand_angle();
        pitch = rand_range(1.04719758f, 3.1415927410125732421875f);
        velocity = vector_from_angles_pal(&D_00223220, speed, angle, pitch);

        spin = rand_below(2) == 0 ? 3 : 0xFD;
        life = (rand_int(20, 40) * 5 + 2) / 6;
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        particle = particle_spawn_falling_flame(&position, &velocity, life, 0xFF8020, spin, 127, 0,
                                 size, size, 0.00392f, 0);
        if (particle) {
            particle[2] = *particle_texture_lists.sprite;
            phase = particle[8] + 32;
        }

        size *= 0.3f;
        particle = particle_spawn_falling_flame(&position, &velocity, life, 0xFFFFFF, spin, 127, 64,
                                 size, size, 0.00392f, 0);
        if (particle) {
            particle[8] = phase;
            particle[2] = *particle_texture_lists.sprite;
        }
    }
}
