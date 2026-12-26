/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *particle_texture_lists[];

/* Throws a spray of spinning spark particles from a point on a visible moby. */
void moby_spray_spinning_sparks(u8 *moby, vu0_q pos, s32 count, f32 radius, f32 size, f32 size2) {
    vu0_q start;
    vu0_q velocity;
    u8 *particle;
    u32 color;
    s32 i;

    if (moby[0x23] >= 0x40) {
        qzero_r(&velocity);
        for (i = 0; i < count; i++) {
            vector_random_speed(&start, 0.0f, radius);
            start = vu0_add_xyz(start, pos);
            color = (rand_int(0x7F, 0xFF) << 24) | 0x804020;
            particle = particle_spawn_size_color_blend(&start, &velocity, rand_int(4, 6), rand_int(-2, 2), color, color,
                                     size * 210000.0f, size2 * 210000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[3] = 0x48;
                particle[2] = particle_texture_lists[0x68][rand_below(4)];
            }
        }
    }
}
