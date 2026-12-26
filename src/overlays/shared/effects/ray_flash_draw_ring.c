/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 draw_camera;
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);

/* Draws a flat ring at an offset along the first axis, its picture turning with the time. */
void ray_flash_draw_ring(const vu0_q *axes, vu0_q place, s32 kind, s32 count, s32 period, u32 alpha, s32 mode, u32 color, f32 offset, f32 size, f32 inner, f32 outer) {
    vu0_q m[4];
    vu0_q first, second;
    vu0_q back = vu0_scale_xyz(axes[0], vu0_float_x(-offset));

    second = axes[2];
    first = axes[1];
    m[0] = vu0_scale_xyz(first, vu0_float_x(size));
    m[1] = vu0_scale_xyz(second, vu0_float_x(size));
    m[2] = back;
    m[3] = vu0_sub_xyz(place, back);
    draw_sphere(&draw_camera, m, count, (f32)(game_frame_count % period) / (f32)period * 2.0f - 1.0f, (alpha << 24) | (color & 0xFFFFFF), kind, mode, inner, outer);
}
