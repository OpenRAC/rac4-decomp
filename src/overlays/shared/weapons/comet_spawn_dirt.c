/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level[2];
extern u8 *particle_texture_table[];
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 color_mix(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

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

        vector_random_in_shell(&velocity, 0.06666667f, 0.09166667f);
        rise = fabs_asm(vu0_lane_z(velocity));
        rise += rand_range(2.0f, 3.5f) * 0.016666668f;
        velocity = vu0_set_zf(velocity, rise);
        size = rand_range(0.06f, 0.22f);
        mix = rand_range(0.0f, 1.5f);
        mix = mix > 1.0f ? 1.0f : mix;
        switch (current_level[0]) {
        case 0xD:
        case 0x21:
        case 0x35:
        case 0x49:
        case 0x770:
            color = color_mix(0x263438, 0x273538, mix);
            break;
        default:
            color = color_mix(comet_dirt_dark_color, comet_dirt_light_color, mix);
            break;
        }
        particle = particle_type_61_spawn(position, &velocity, rand_int(45, 90), color, -2, 0xC8, 0x10,
                                     size * 210000.0f, size * 210000.0f, 0.0043333336f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_table[0x61][rand_below(3) + 10];
            particle[3] = 0x44;
        }
    }
}
