/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    u8 *x10;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
s32 surface_mark_scatter_colors[2] = {0xDF5786AE, 0xDF2E475C};
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a burst of twenty particles scattered around a point. */
void surface_mark_spawn_scatter(vu0_q center) {
    vu0_q pos;
    vu0_q velocity = vu0_pack(vu0_pair_const(0x3C4CCCCE, 0), vu0_pair_const(0, 0));
    s32 i;

    for (i = 0; i < 20; i++) {
        vector_random_speed(&pos, 0.0f, 1.25f);
        pos = vu0_add_xyz(pos, center);
        {
            s32 color = surface_mark_scatter_colors[rand_below(2)];
            s32 life = rand_int(100, 160);
            s32 rgb = color & 0xFFFFFF;
            s32 spin = rand_int(-1, 1);
            f32 t = rand_range(0.2f, 0.8f);
            u8 *particle = particle_spawn_size_color_blend(&pos, &velocity, life, spin, color, rgb, 0, 210000.0f, 315000.0f, t);

            s32 kind;

            kind = 0x44;
            if (particle != NULL) {
                particle[2] = particle_texture_table.x10[0];
                particle[3] = kind;
            }
        }
}
}
