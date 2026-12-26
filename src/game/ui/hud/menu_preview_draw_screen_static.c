/* cflags: -G16 -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* The quad that is being drawn: its corners, colours and texture coordinates. */
typedef struct {
    vu0_q *points;
    s32 *colors;
    f32 *coords;
} DrawContext;

/* Where the camera is and its three axes. */
typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    vu0_q axes[3];
} View;

extern u8 menu_preview_static_active;
extern s32 D_002209B8;
extern s32 game_frame_count;
extern DrawContext D_00221270;
extern View camera_position[];
extern u8 billboard_texture_coords[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_range(f32, f32);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* A quad in front of the camera, at a distance; size is half its width and height. */
static __inline__ void place_quad(vu0_q away, vu0_q size) {
    const vu0_q *axes = camera_position[0].axes;
    vu0_q center, corner;
    center = vu0_add_xyz(camera_position[0].position, vu0_scale_xyz(axes[0], away));
    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221270.points[0] = corner;
    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221270.points[1] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221270.points[2] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221270.points[3] = corner;
}

/* One colour for all four corners. */
static __inline__ void set_colors(s32 color) {
    D_00221270.colors[0] = color;
    D_00221270.colors[1] = color;
    D_00221270.colors[2] = color;
    D_00221270.colors[3] = color;
}

/* The texture coordinates of the whole texture. */
static __inline__ void set_coords(void) {
    copy_aligned(D_00221270.coords, entry(billboard_texture_coords, 3), 0x20);
}

/* Draws the quad with a texture and a blend mode. */
static __inline__ void draw_quad(s32 texture, s32 blend) {
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, blend, 1, 1);
    draw_buffers_submit_quad(&D_00221270, 1);
}

/* Draws the quads that cover the whole screen: a dark one, a noise that slides over it and flickers, and fine lines. */
void menu_preview_draw_screen_static(void) {
    vu0_q near = vu0_const_x(0x3F000000);
    vu0_q size = vu0_const_x(0x3F800000);

    if (menu_preview_static_active) {
        place_quad(near, size);
        set_coords();
        set_colors(0);
        draw_quad(0x16, 1);
    }
    place_quad(vu0_const_x(0x41200000), vu0_const_x(0x40E00000));
    set_coords();
    set_colors(0x80000000);
    draw_quad(0x16, 4);
    D_002209B8 |= 1;
    place_quad(near, size);
    set_coords();
    D_00221270.coords[0] = D_00221270.coords[0] * 0.5f + (f32)(game_frame_count % 500) / 500.0f;
    D_00221270.coords[2] = D_00221270.coords[2] * 0.5f + (f32)(game_frame_count % 500) / 500.0f;
    D_00221270.coords[4] = D_00221270.coords[4] * 0.5f + (f32)(game_frame_count % 500) / 500.0f;
    D_00221270.coords[6] = D_00221270.coords[6] * 0.5f + (f32)(game_frame_count % 500) / 500.0f;
    D_00221270.coords[1] *= 0.5f;
    D_00221270.coords[3] *= 0.5f;
    D_00221270.coords[5] *= 0.5f;
    D_00221270.coords[7] *= 0.5f;
    set_colors(color_mix(0x25103940, 0, rand_range(0.3f, 0.4f)));
    draw_quad(0x1F, 9);
    set_coords();
    set_coords();
    D_00221270.coords[0] *= 40.0f;
    D_00221270.coords[2] *= 40.0f;
    D_00221270.coords[4] *= 40.0f;
    D_00221270.coords[6] *= 40.0f;
    D_00221270.coords[1] *= 40.0f;
    D_00221270.coords[3] *= 40.0f;
    D_00221270.coords[5] *= 40.0f;
    D_00221270.coords[7] *= 40.0f;
    set_colors(0x40000000);
    draw_quad(0x1C, 5);
}
