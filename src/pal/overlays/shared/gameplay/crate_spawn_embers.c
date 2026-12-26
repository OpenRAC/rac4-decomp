/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

extern u8 *particle_texture_table[];
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Throws eight embers from random points above an object in random level directions. */
void crate_spawn_embers(Object *object)
{
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 0; i < 8; i++) {
        f32 x = rand_range_pal(-1.0f, 1.0f);
        f32 y = rand_range_pal(-1.0f, 1.0f);
        f32 z = rand_range_pal(0.0f, 1.0f);
        f32 side;
        f32 ahead;
        u8 *ember;

        position = vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z));
        position = vu0_add_xyz(position, object->position);
        side = rand_range_pal(-2.0f, 2.0f) * 0.020000001f;
        ahead = rand_range_pal(-2.0f, 2.0f) * 0.020000001f;
        velocity = vu0_join(vu0_xy_mixed(side, ahead), vu0_z_const(0));
        ember = particle_spawn_size_color_blend(&position, &velocity, rand_int_pal(25, 35), 10, 0xFF804020, 0x30804020,
                              840000.0f, 42000.0f, 0.0f, 1);
        if (ember != 0) {
            ember[2] = particle_texture_table[0x61][14];
        }
    }
}
