/* cflags: @divpad -mvu0-use-vf0-vf4 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 D_L00_00222350;
extern s32 *quad_colors;
extern f32 *D_L00_00222358;
f32 quad_corner_x_offsets[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 quad_corner_y_offsets[4] = {0.5f, -0.5f, 0.5f, -0.5f};
extern vu0_q mp_players_pal[];
f32 scene_screen_glint_half_width = 0.02f;
f32 scene_screen_glint_texcoord_offset = 0.02f;
s32 scene_screen_glint_color = 0x80F0F0F;
s32 scene_screen_glint_second_color = 0xFF080808;
f32 scene_screen_glint_speed = -0.006f;
f32 scene_screen_glint_surface_lift = 0.0001f;

extern s32 timer_tick_byte_unclamped(void *);
extern void gs_set_tex0_cached(void *, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern s32 rand_int_pal(s32, s32);

static inline void set_colors(s32 color)
{
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;
}

/* Draw a band of light across the panel with the given corners, lifted a little towards the camera, and slide
   it along by the object's speed. Past the end it starts again after a random delay, during which nothing is drawn. */
void scene_screen_draw_glint(u8 *glint, vu0_q *corners, u64 texture)
{
    vu0_q normal, view, origin, a, b, sum, saved[1];
    f32 lift, facing;
    s32 acc;

    if (timer_tick_byte_unclamped(glint + 0x33) == 0 || *(f32 *)(glint + 0x38) != 0.0f) {
        return;
    }
    if (texture != 0) {
        gs_set_tex0_cached(&D_L00_00222350, texture);
    }
    if (glint[0x31]) {
        gs_set_blend_mode(&D_L00_00222350, 0, 2, 1);
        set_colors(scene_screen_glint_second_color);
    } else {
        gs_set_blend_mode(&D_L00_00222350, 2, 2, 1);
        set_colors(scene_screen_glint_color);
    }
    origin = corners[0];
    a = vu0_sub_xyz(corners[1], origin);
    view = vu0_sub_xyz(mp_players_pal[0], origin);
    b = vu0_sub_xyz(corners[2], origin);
    normal = vu0_cross_acc(a, b, a, acc);
    lift = scene_screen_glint_surface_lift;
    sum = vu0_sum_acc(vu0_mul(normal, view), vu0_ones(), acc);
    saved[0] = sum;
    facing = vu0_read_x(sum);
    if (!(facing > 0.0f)) {
        lift = -lift;
    }
    normal = vu0_resize_at(&normal, lift);
    ((vu0_q *)D_L00_00222350)[0] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) - scene_screen_glint_half_width), acc), normal);
    ((vu0_q *)D_L00_00222350)[1] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) + scene_screen_glint_half_width), acc), normal);
    ((vu0_q *)D_L00_00222350)[2] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) - scene_screen_glint_half_width), acc), normal);
    ((vu0_q *)D_L00_00222350)[3] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) + scene_screen_glint_half_width), acc), normal);
    D_L00_00222358[0] = *(f32 *)(glint + 0x24) * quad_corner_x_offsets[0] + 0.5f + scene_screen_glint_texcoord_offset;
    D_L00_00222358[2] = *(f32 *)(glint + 0x24) * quad_corner_x_offsets[1] + 0.5f + scene_screen_glint_texcoord_offset;
    D_L00_00222358[4] = *(f32 *)(glint + 0x24) * quad_corner_x_offsets[2] + 0.5f - scene_screen_glint_texcoord_offset;
    D_L00_00222358[6] = *(f32 *)(glint + 0x24) * quad_corner_x_offsets[3] + 0.5f - scene_screen_glint_texcoord_offset;
    D_L00_00222358[1] = *(f32 *)(glint + 0x28) * lerp_float_pal(quad_corner_y_offsets[0], quad_corner_y_offsets[1], *(f32 *)(glint + 0x34) - scene_screen_glint_half_width) + 0.5f;
    D_L00_00222358[3] = *(f32 *)(glint + 0x28) * lerp_float_pal(quad_corner_y_offsets[1], quad_corner_y_offsets[0], *(f32 *)(glint + 0x34) - scene_screen_glint_half_width) + 0.5f;
    D_L00_00222358[5] = *(f32 *)(glint + 0x28) * lerp_float_pal(quad_corner_y_offsets[2], quad_corner_y_offsets[3], *(f32 *)(glint + 0x34) - scene_screen_glint_half_width) + 0.5f;
    D_L00_00222358[7] = *(f32 *)(glint + 0x28) * lerp_float_pal(quad_corner_y_offsets[3], quad_corner_y_offsets[2], *(f32 *)(glint + 0x34) - scene_screen_glint_half_width) + 0.5f;
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
    *(f32 *)(glint + 0x34) += scene_screen_glint_speed;
    if (*(f32 *)(glint + 0x34) <= scene_screen_glint_half_width) {
        *(f32 *)(glint + 0x34) += 1.0f;
        glint[0x33] = (rand_int_pal(0x3C, 0xF0) * 5 + 2) / 6;
    }
    if (*(f32 *)(glint + 0x34) >= 1.0f - scene_screen_glint_half_width) {
        *(f32 *)(glint + 0x34) = 1.0f - scene_screen_glint_half_width;
    }
}
