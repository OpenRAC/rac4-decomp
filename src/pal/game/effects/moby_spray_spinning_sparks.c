/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *particle_texture_lists[];

/* A colour with an alpha value. */
static __inline__ u32 with_alpha(u32 color, s32 alpha) {
    return (alpha << 24) | color;
}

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
            vector_random_speed_pal(&start, 0.0f, radius);
            start = vu0_add_xyz(start, pos);
            color = with_alpha(0x804020, rand_int_pal(0x7F, 0xFF));
            particle = particle_spawn_size_color_blend(&start, &velocity, (rand_int_pal(4, 6) * 5 + 2) / 6, rand_int_pal(-2, 2), color, color,
                                     size * 210000.0f, size2 * 210000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[3] = 0x48;
                particle[2] = particle_texture_lists[0x68][rand_below_pal(4)];
            }
        }
    }
}
