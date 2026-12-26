/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern void explosion_smoke_colors_get(const u32 *, u32 *, u32 *, s32 *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *particle_texture_lists[];


/* Spawns count spinning sprites of color kind mode at a position, moving along a direction with random extra speed; about one in three is a smaller, faint one. */
void eruption_smoke_spawn(u8 *moby, vu0_q *position, s32 life, s32 count, s32 mode, vu0_q *direction, f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 spread) {
    vu0_q velocity;
    vu0_q axis;
    u32 color1, color2;
    s32 flag;
    s32 alpha = 127;
    s32 smoky;
    s32 color;
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 mask = vars[0xBD];

    smoky = rand_below_pal(3) == 0;
    if (smoky) {
        mode = 4;
        start_size *= 0.7f;
        end_size *= 0.7f;
        alpha = 48;
    }
    explosion_smoke_colors_get((const u32 *)&mode, &color1, &color2, &flag);
    if (vars[0xBE] == 0) {
        velocity = vu0_resize_copy(*direction, speed * 0.020000001f);
    } else {
        gravity = 0.0f;
        velocity = 0;
    }
    axis = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    if (count > 0) {
        do {
            u8 *particle;
            if (vars[0xBE] == 0) {
                vu0_q temp = vu0_scale_xyz(axis, vu0_float_x(rand_range_pal(0.2f, spread) * 0.020000001f));
                velocity = vu0_add_xyz(temp, velocity);
            }
            color = rand_below_pal(2) ? color2 : color1;
            if (smoky) {
                color |= alpha << 24;
            } else {
                color |= vars[0xBC] << 24;
            }
            if (moby[0x20] == 2) {
                mask = 0;
            }
            particle = particle_spawn_size_color_blend(position, &velocity, life, rand_int_pal(-2, 2), color, color & ((mask << 24) | 0xFFFFFF),
                                     start_size * *(f32 *)(vars + 0xB8) * 210000.0f, end_size * *(f32 *)(vars + 0xB8) * 210000.0f, gravity, 0);
            if (particle) {
                particle[2] = smoky ? particle_texture_lists[0x61][4] : particle_texture_lists[4][0];
                particle[3] = 68;
            }
            --count;
        } while (count);
    }
}
