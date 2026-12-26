/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "pal/particle_table.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} BurstSource;

extern s32 D_00223220;
extern vu0_q vector_random_in_box(f32 range);
extern s32 rand_int(s32 a0, s32 a1);
extern s32 rand_below(s32 a0);
extern f32 rand_range(f32 a0, f32 a1);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);

/* Spawns 60 particles around self->f10 with a random direction, color, size, growth and fade. */
void particle_burst_spawn(BurstSource *self)
{
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 59; i >= 0; i--) {
        vu0_q offset = vector_random_in_box(0.5f);
        vu0_q direction;
        vu0_q drift;
        f32 a;
        f32 b;
        f32 c;
        s32 life;
        s32 color;
        f32 size;
        f32 grow;
        f32 fade;
        u8 *particle;

        position = vu0_add_xyz(self->position, offset);
        a = rand_range(0.160000011f, 0.24000001f);
        b = rand_angle();
        c = rand_range(0.0f, 0.785398f);
        direction = vector_from_angles_pal(&D_00223220, a, b, c);
        drift = vector_random_in_box(0.0200000014f);
        velocity = vu0_add_xyz(direction, drift);
        life = rand_int(40, 80);
        color = color_mix_pal(0x808080, 0xFFFFFF, rand_range(0.0f, 1.0f));
        size = rand_range(210000.0f, 262500.0f);
        grow = rand_range(525000.0f, 840000.0f);
        fade = rand_range(0.002f, 0.004f);
        particle = particle_spawn_falling_flame(&position, &velocity, life, color, rand_below(2) ? 1 : -1, 0x60, 0,
                                 size, grow, fade, 0);
        if (particle != NULL) {
            particle[2] = particle_texture_table.x1F0[1];
            particle[3] = 0x44;
        }
    }
}
