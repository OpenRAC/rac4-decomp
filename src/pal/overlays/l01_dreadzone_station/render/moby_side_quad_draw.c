/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern vu0_q *quad_corners;
extern s32 *quad_colors;
extern void *quad_uvs;
extern u8 strip_texcoord_sets[];

extern void gs_set_texture_pal(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern s32 color_mix_pal(s32, s32, f32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_joint_world_position_pal(u8 *, s32, vu0_q *);
extern void draw_buffers_submit_quad_pal(void *context, s32 flags);

static __inline__ u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

/* Draws the textured quad beside a moby in one of its first three states, grey at first and then fading in. */
void moby_side_quad_draw(u8 *moby)
{
    vu0_q center;

    if (moby[0x67] < 3) {
        u8 *vars = *(u8 **)(moby + 0xAC);

        gs_set_texture_pal(&quad_corners, 0x16);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        if (moby[0x67] < 2) {
            quad_colors[0] = 0xFF808080;
            quad_colors[1] = 0xFF808080;
            quad_colors[2] = 0xFF808080;
            quad_colors[3] = 0xFF808080;
        } else if (moby[0x67] == 2) {
            s32 color = color_mix_pal(0x808080, 0xFF808080, *(s32 *)(vars + 0x1C) * (1.0f / 100.0f));

            quad_colors[0] = color;
            quad_colors[1] = color;
            quad_colors[2] = color;
            quad_colors[3] = color;
        }
        copy_aligned(quad_uvs, entry(strip_texcoord_sets, 3), 0x20);
        moby_joint_world_position_pal(moby, 1, &center);
        {
            vu0_q side;
            vu0_q up;
            vu0_q right;
            vu0_q corner;
            vu0_q four;

            center = vu0_add_z(center, vu0_const_x(0x3F800000));
            side = vu0_scale_xyz(*(vu0_q *)(moby + 0xD0), vu0_const_x(0x40600000));
            center = vu0_add_xyz(center, side);
            four = vu0_const_x(0x40800000);
            up = vu0_scale_xyz(*(vu0_q *)(moby + 0xE0), four);
            corner = vu0_add_xyz(center, up);
            right = vu0_scale_xyz(*(vu0_q *)(moby + 0xC0), four);
            quad_corners[0] = vu0_add_xyz(corner, right);
            quad_corners[1] = vu0_sub_xyz(corner, right);
            corner = vu0_sub_xyz(center, up);
            quad_corners[2] = vu0_add_xyz(corner, right);
            quad_corners[3] = vu0_sub_xyz(corner, right);
        }
        draw_buffers_submit_quad_pal(&quad_corners, 1);
    }
}
