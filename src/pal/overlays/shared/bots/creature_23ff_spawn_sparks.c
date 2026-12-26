/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    u8 *f10;
    u8 pad14[0x184 - 0x14];
    u8 *f184;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
extern f32 rand_range_signed_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern u8 *particle_spawn_size_color_blend(u8 *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Puts thirty sparks around the moby in random directions when the mode is 1. Always returns 1. */
s32 creature_23ff_spawn_sparks(u8 *moby, s32 mode) {
    vu0_q velocity;
    f32 x;
    f32 y;
    s32 i;
    s32 side;
    s32 color;
    u8 *particle;

    if (mode == 1) {
        velocity = vu0_join(vu0_pair_const(0, 0), vu0_pair_const(0, 0));
        for (i = 0; i < 30; i++) {
            x = rand_range_signed_pal(0.0f, 0.05f);
            y = rand_range_signed_pal(0.0f, 0.05f);
            velocity = vu0_set_xy(velocity, vu0_join(vu0_quad_floats(x, y), vu0_pair_const(0, 0)));
            side = rand_int_pal(-1, 1);
            color = 0x133E49;
            if (rand_below_pal(2)) {
                color = 0x302A5C68;
            }
            particle = particle_spawn_size_color_blend(moby + 0x10, &velocity, 0x19, side, color, 0x133E49, 0,
                                     0.9f * 210000.0f, 0.315f * 210000.0f, rand_range_pal(0.6f, 1.0f));
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[3] = 0x44;
                particle[2] = rand_below_pal(6) ? particle_texture_table.f10[0] : particle_texture_table.f184[3];
            }
        }
    }
    return 1;
}
