/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    u8 *x10;
    u8 pad14[0x198 - 0x14];
    u8 *x198;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
s32 dirt_burst_sprite_colors[2] = { 0xDF5786AE, 0xDF2E475C };
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Moves a point by a step. */
static __inline__ void add_to(vu0_q *point, const vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

/* Throws count sprites out of a box around center, each drifting along x, and picks their texture and blend. */
void dirt_burst_throw_sprites(vu0_q center, s32 count, s32 life, s32 colors, s32 alternate, f32 spread, f32 height)
{
    vu0_q axis = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 speed = rand_range_pal(0.2f, 1.0f) * 0.020000001f;
        s32 color;
        f32 offset;
        s32 spin;
        u8 *particle;

        qzero(&position);
        velocity = vu0_scale_f(axis, speed);
        offset = rand_range_pal(-spread, spread);
        position = vu0_add_x(position, vu0_float_x(offset));
        offset = rand_range_pal(-spread, spread);
        position = vu0_add_y(position, vu0_float_x(offset));
        offset = height + rand_range_pal(-0.15f, 0.15f);
        position = vu0_add_z(position, vu0_float_x(offset));
        add_to(&position, &center);
        color = dirt_burst_sprite_colors[rand_below_pal(colors)];
        spin = rand_int_pal(-2, 2);
        particle = particle_spawn_size_color_blend(&position, &velocity, life, spin, color, color & 0xFFFFFF, rand_range_pal(0.7f, 1.25f) * 210000.0f,
                                 630000.0f, 0.25f, 0);
        if (particle != 0) {
            particle[2] = (alternate && rand_below_pal(3)) ? particle_texture_table.x198[rand_int_pal(1, 3)] : particle_texture_table.x10[0];
            particle[3] = (alternate && rand_below_pal(colors)) ? 0x48 : 0x44;
        }
    }
}
