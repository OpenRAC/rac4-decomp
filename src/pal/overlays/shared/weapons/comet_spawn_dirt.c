/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 current_level[2];
extern u8 *particle_texture_table[];
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

s32 comet_dirt_light_color = 0x808080;
s32 comet_dirt_dark_color = 0x404040;

/* Throws two bits of dirt up from a point, in a mix of two colours that depend on the level. */
void comet_spawn_dirt(vu0_q *position)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        vu0_q velocity;
        f32 rise;
        f32 size;
        f32 mix;
        s32 color;
        u8 *particle;

        vector_random_in_shell(&velocity, 0.080000006f, 0.11000001f);
        rise = fabs_asm(vu0_lane_z(velocity));
        rise += rand_range_pal(2.0f, 3.5f) * 0.020000001f;
        velocity = vu0_set_zf(velocity, rise);
        size = rand_range_pal(0.06f, 0.22f);
        mix = rand_range_pal(0.0f, 1.5f);
        mix = mix > 1.0f ? 1.0f : mix;
        switch (current_level[0]) {
        case 0xD:
        case 0x21:
        case 0x35:
        case 0x49:
        case 0x770:
            color = color_mix_pal(0x263438, 0x273538, mix);
            break;
        default:
            color = color_mix_pal(comet_dirt_dark_color, comet_dirt_light_color, mix);
            break;
        }
        particle = func_L00_0061AB40(position, &velocity, rand_int_pal(37, 75), color, -2, 0xC8, 0x10,
                                     size * 210000.0f, size * 210000.0f, 0.0062400005f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_table[0x61][rand_below_pal(3) + 10];
            particle[3] = 0x44;
        }
    }
}
