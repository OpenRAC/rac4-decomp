/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
} ParticleTable;

extern ParticleTable particle_texture_lists;
extern s32 D_00223450;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_random_in_box(f32 range);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_falling_flame(vu0_q *position, vu0_q *velocity, s32 life, s32 color,
                         s32 spin, s32 alpha, s32 flags, f32 size, f32 grow, f32 fade, s32 mode);

/* Throws one to three sparks from around the given point: each an orange glow with a smaller white core. */
void sparking_lift_throw_sparks_l02(vu0_q *origin) {
    vu0_q position;
    vu0_q velocity;
    vu0_q offset;
    s32 n;
    s32 i;
    s32 spin;
    s32 life;
    u8 tint;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    u8 *particle;

    n = rand_int(1, 3);
    for (i = 0; i < n; i++) {
        position = *origin;
        offset = vector_random_in_box(0.3f);
        position = vu0_add_xyz(position, offset);
        tint = 0;
        speed = rand_range(3.0f, 5.5f) * 0.016666668f;
        heading = rand_angle();
        elevation = rand_range(1.0471976f, 3.1415927f);
        velocity = vector_from_angles(&D_00223450, speed, heading, elevation);
        spin = rand_below(2) == 0 ? 3 : 0xFD;
        life = rand_int(20, 40);
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        particle = particle_spawn_falling_flame(&position, &velocity, life, 0xFF8020, spin, 0x7F, 0, size, size, 0.0027222224f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_lists.sprite[0];
            tint = particle[8] + 0x20;
        }
        size *= 0.3f;
        particle = particle_spawn_falling_flame(&position, &velocity, life, 0xFFFFFF, spin, 0x7F, 0x40, size, size, 0.0027222224f, 0);
        if (particle != 0) {
            particle[8] = tint;
            particle[2] = particle_texture_lists.sprite[0];
        }
    }
}
