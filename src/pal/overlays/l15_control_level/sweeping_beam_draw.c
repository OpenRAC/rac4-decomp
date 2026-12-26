/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[0x170];
    vu0_q start_point;
    vu0_q end_point;
    u8 pad190[0xC];
    f32 f19C;
    f32 first_scroll;
    f32 second_scroll;
} SweepingBeamVars;

typedef struct {
    u8 pad00[0xAC];
    SweepingBeamVars *pvars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} quad_colors;
extern u8 billboard_texture_coords[];
extern vu0_q camera_eye_position;

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A row of the table of texture corners. */
static __inline__ const TexCoord *entry(const u8 *table, s32 index) {
    return (const TexCoord *)(table + index * 0x20);
}

/* Moves a scroll offset on, keeping it below its end. */
static __inline__ void scroll(f32 *offset, f32 step) {
    *offset += step;
    if (*offset >= -6.0f) {
        *offset -= 1.0f;
    }
}

/* Gives the four corners one color. */
static __inline__ void set_color(u32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* Scales and moves the four texture corners of a table row. */
static __inline__ void set_corners(const TexCoord *row, f32 scale_u, f32 scale_v, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.texcoords[i].u = row[i].u * scale_u + u;
        quad_colors.texcoords[i].v = row[i].v * scale_v + v;
    }
}

/* Draws a strip from one point to another that faces the camera. */
static __inline__ void draw_strip(const vu0_q *from, const vu0_q *to, f32 width, f32 bias) {
    vu0_q saved[2];
    vu0_q eye, along, t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(camera_eye_position, *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -bias, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = vu0_add_xyz(*from, near_side);
    quad_corners[1] = vu0_add_xyz(*from, far_side);
    quad_corners[2] = vu0_add_xyz(*to, near_side);
    quad_corners[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}

/* Draws a beam between two points as two strips whose textures scroll along it. */
void sweeping_beam_draw(Moby *moby) {
    SweepingBeamVars *vars = moby->pvars;
    f32 scale;

    scroll(&vars->first_scroll, 0.24000001f);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture_pal(&quad_corners, 0x1F);
    set_color(0x80808080);
    scale = vars->f19C * 0.5f;
    scale = fmin_asm(scale, 12.0f);
    set_corners(entry(billboard_texture_coords, 1), 1.0f, scale, 0.0f, vars->first_scroll);
    draw_strip(&vars->start_point, &vars->end_point, 0.15f, 0.0f);
    scroll(&vars->second_scroll, 0.072000004f);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture_pal(&quad_corners, 0xE);
    set_color(0x80204080);
    scale = vars->f19C * 0.2f;
    scale = fmin_asm(scale, 12.0f);
    set_corners(entry(billboard_texture_coords, 3), scale, 1.0f, vars->second_scroll, 0.0f);
    draw_strip(&vars->start_point, &vars->end_point, 0.9f, 0.0f);
}
