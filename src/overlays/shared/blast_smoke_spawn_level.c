/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_00223120[2];
extern u8 *particle_texture_table[];
extern vu0_q gravity_get_direction(vu0_q, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_flyer(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);

typedef struct {
    u8 pad[0x10];
    vu0_q position;
} Object;

/* One frame of a blast's smoke: three rising puffs coloured by the level, and a ray in a small random direction. */
void blast_smoke_spawn_level(Object *blast)
{
    vu0_q position, velocity, start, direction;
    vu0_q ones = vu0_ones();
    s32 level = 0;
    s32 i;

    gravity_get_direction(blast->position, 1);
    for (i = 2; i >= 0; i--) {
        f32 pitch = rand_range(-0.9599311f, -1.3962634f);
        f32 yaw = rand_angle();
        f32 size;
        vu0_q offset;
        s32 color;
        u8 *particle;

        velocity = vector_from_angles(D_00223120, rand_range(0.0f, 0.5f) * 0.016666668f, yaw, pitch);
        size = rand_range(0.65f, 0.85f) * 210000.0f;
        offset = vector_random_components_in_range(0.0f, 0.3f);
        position = vu0_add_xyz(blast->position, offset);
        color = 0x28323232;
        if (level >= 2) {
            color = (color & 0xFF000000) | 0x204080;
        }
        particle = particle_spawn_spinning_flyer(&position, &velocity, color, 0x08101010, size, 0.5f, rand_int(15, 25), 1, 1, -1, 1);
        if (particle != 0) {
            particle[2] = particle_texture_table[0x5B][1];
            if (level == 2) {
                particle[2] = particle_texture_table[0x5B][3];
            }
            if (level == 3) {
                particle[2] = particle_texture_table[0x5B][3];
            }
        }
    }
    vector_random_speed(&start, 0.0f, 0.025f);
    start = vu0_add_xyz(start, blast->position);
    direction = vu0_sub_xyz(blast->position, start);
    direction = vu0_resize_by(&direction, -0.012500001f, ones);
    particle_spawn_ray(&start, &direction, 20, 5.0f);
}
