/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x69];
    u8 kind;
} Moby;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

f32 beam_brightness = 0.0f;

extern s32 D_002202F8;
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern vu0_q camera_eye_position;
extern vu0_q camera_view_axes[];
extern u8 billboard_texture_coords[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);

static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static __inline__ void set_xyz(vu0_q *to, vu0_q v) {
    *to = vu0_set_xyz(*to, v);
}

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners of a sheet one colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* Draws a beam between two points as three strips, each a little nearer to the camera; its brightness fades out. */
void beam_draw_layered(Moby *moby, f32 power, s32 frame, vu0_q from, vu0_q to) {
    s32 outer, middle, inner;
    vu0_q *points;
    vu0_q near_from, near_to, mid_from, mid_to;
    vu0_q push, shift;
    vu0_q side;
    f32 scroll;
    s32 acc;

    if (power < 1.0f) {
        beam_brightness = power;
    } else {
        beam_brightness *= 0.8f;
    }
    if (moby->kind == 3) {
        outer = ((s32)(beam_brightness * 31.0f) << 24) | 0xFF113F;
        middle = ((s32)(beam_brightness * 63.0f) << 24) | 0xF77F3F;
        inner = ((s32)(beam_brightness * 255.0f) << 24) | 0x8F3F1F;
    } else {
        outer = ((s32)(beam_brightness * 31.0f) << 24) | 0xFF0000;
        middle = ((s32)(beam_brightness * 63.0f) << 24) | 0xFF0000;
        inner = ((s32)(beam_brightness * 255.0f) << 24) | 0xFF0000;
    }
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 16);
    set_colors(outer);
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    points = quad_corners;
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    push = vu0_resize_own(vu0_sub_xyz(camera_eye_position, from), 0.2f);
    near_from = push;
    points[0] = vu0_add_xyz(points[0], near_from);
    push = vu0_resize_own(vu0_sub_xyz(camera_eye_position, to), 0.2f);
    near_to = push;
    push = points[2];
    push = vu0_add_xyz(push, near_to);
    points[2] = push;
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(camera_view_axes[2], vu0_float_x(power * 5.0f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    draw_buffers_submit_quad(&quad_corners, 1);
    gs_set_texture(&quad_corners, 16);
    set_colors(middle);
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    shift = vu0_resize_at(&near_from, 0.275f);
    mid_from = shift;
    points[0] = vu0_add_xyz(points[0], mid_from);
    shift = vu0_resize_at(&near_to, 0.275f);
    mid_to = shift;
    shift = points[2];
    shift = vu0_add_xyz(shift, mid_to);
    points[2] = shift;
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(camera_view_axes[2], vu0_float_x(power * 2.4f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    draw_buffers_submit_quad(&quad_corners, 1);
    gs_set_texture(&quad_corners, 44);
    set_colors(inner);
    points[0] = vu0_set_xyz(points[0], to);
    points[2] = vu0_set_xyz(points[2], from);
    add_to(&points[2], vu0_resize_at_acc(&mid_from, 0.29f, &acc));
    add_to(&points[0], vu0_resize_at_acc(&mid_to, 0.29f, &acc));
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(camera_view_axes[2], vu0_float_x(power * 0.5f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    scroll = frame * 0.06f;
    if (scroll > 8.0f) {
        scroll -= (f32)((s32)(scroll * 0.125f) << 3);
    }
    ((TexCoord *)quad_colors.texcoords)[0].u = scroll + 0.0f;
    ((TexCoord *)quad_colors.texcoords)[1].u = scroll + 0.0f;
    ((TexCoord *)quad_colors.texcoords)[2].u = scroll + 1.0f;
    ((TexCoord *)quad_colors.texcoords)[3].u = scroll + 1.0f;
    quad_colors.colors[0] = inner & 0xFFFFFF;
    quad_colors.colors[1] = inner & 0xFFFFFF;
    draw_buffers_submit_quad(&quad_corners, 1);
}
