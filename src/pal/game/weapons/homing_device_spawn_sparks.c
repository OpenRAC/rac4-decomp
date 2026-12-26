/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { u8 pad0[0x10]; vu0_q position; } Moby;
extern u8 *particle_texture_lists[];
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawns two particles in random directions from an object. */
void homing_device_spawn_sparks(Moby *object, f32 speed)
{
    vu0_q pos[1];
    vu0_q vel[1];
    u32 color;
    s32 i;
    u8 *particle;
    s32 first;

    qzero_r(vel);
    for (i = 0; i < 2; i++) {
        vector_random_speed_pal(pos, 0.05f, speed);
        color = 0x7F80DFFF;
        pos[0] = vu0_add_xyz(pos[0], object->position);
        if (rand_below_pal(2)) {
            color = 0x7F407FFF;
        }
        first = rand_int_pal(8, 17);
        particle = particle_spawn_size_color_blend(pos, vel, first, rand_int_pal(-2, 2), color, color & 0xFFFFFF, 31500.002f, 31500.002f, 7.0f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_lists[53][0];
        }
    }
}
