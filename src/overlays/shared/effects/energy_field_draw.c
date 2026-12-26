/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Post;

typedef struct {
    u8 pad00[0x124];
    Post *post;
    u8 pad128[0x134 - 0x128];
    f32 size;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef f32 Corner[2];

extern s32 game_frame_count;
extern s32 current_level;
extern struct {
    vu0_q *corners;
    u32 *colors;
} quad_corners;
extern f32 (*quad_uvs)[2];
extern u8 quad_uv_table[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);

/* A little more than the same width. */
static __inline__ vu0_q wider(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3F823D71));
}

/* Entry i of a table of texture coordinates. */
static __inline__ const Corner *entry(const u8 *table, s32 i) {
    return (const Corner *)(table + i * 0x20);
}

/* Gives the four corners of the quad one colour. */
static __inline__ void set_colors(u32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* Draws the quad with a scrolling texture. */
static __inline__ void draw(const Corner *uv, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_uvs[i][0] = uv[i][0] + u;
        quad_uvs[i][1] = uv[i][1] + v;
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws an energy field between two posts: the field itself, a thin line at each side and a wider halo. */
void energy_field_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, side, k;
    vu0_q a, b, c;
    f32 scroll;
    s32 period;

    gs_set_texture(&quad_corners, 0x4D);
    up = vars->post->basis[2];
    k = vu0_load_x(vars->size);
    up = vu0_scale_xyz(up, k);
    side = vars->post->basis[1];
    side = vu0_scale_xyz(side, k);
    a = vu0_add_xyz(vars->post->position, up);
    quad_corners.corners[0] = vu0_add_xyz(a, side);
    quad_corners.corners[1] = vu0_sub_xyz(a, side);
    a = vars->post->position;
    quad_corners.corners[2] = vu0_add_xyz(a, side);
    quad_corners.corners[3] = vu0_sub_xyz(a, side);
    period = 180;
    scroll = (f32)(game_frame_count % period) / (f32)period;
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    if (current_level == 5 || current_level == 25 || current_level == 45 || current_level == 65) {
        set_colors(0xA0100402);
    } else {
        set_colors(0xBF100402);
    }
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture(&quad_corners, 0xD);
    a = vu0_add_xyz(vars->post->position, up);
    b = wider(side);
    quad_corners.corners[0] = vu0_add_xyz(a, side);
    quad_corners.corners[1] = vu0_add_xyz(a, b);
    a = vars->post->position;
    quad_corners.corners[2] = vu0_add_xyz(a, side);
    quad_corners.corners[3] = vu0_add_xyz(a, b);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture(&quad_corners, 0xD);
    a = vu0_add_xyz(vars->post->position, up);
    b = wider(side);
    quad_corners.corners[0] = vu0_sub_xyz(a, side);
    quad_corners.corners[1] = vu0_sub_xyz(a, b);
    a = vars->post->position;
    quad_corners.corners[2] = vu0_sub_xyz(a, side);
    quad_corners.corners[3] = vu0_sub_xyz(a, b);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture(&quad_corners, 0xD);
    c = wider(up);
    b = wider(side);
    a = vu0_add_xyz(vars->post->position, c);
    quad_corners.corners[0] = vu0_add_xyz(a, b);
    quad_corners.corners[1] = vu0_sub_xyz(a, b);
    a = vu0_add_xyz(vars->post->position, up);
    quad_corners.corners[2] = vu0_add_xyz(a, b);
    quad_corners.corners[3] = vu0_sub_xyz(a, b);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 1), 0.0f, scroll);
    draw(entry(quad_uv_table, 6), 0.0f, scroll);
}
