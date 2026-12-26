/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
} D_L00_00222350;
extern f32 (*D_L00_00222358)[2];
extern u8 quad_uv_table[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);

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
    D_L00_00222350.colors[0] = color;
    D_L00_00222350.colors[1] = color;
    D_L00_00222350.colors[2] = color;
    D_L00_00222350.colors[3] = color;
}

/* Draws the quad with a scrolling texture. */
static __inline__ void draw(const Corner *uv, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_L00_00222358[i][0] = uv[i][0] + u;
        D_L00_00222358[i][1] = uv[i][1] + v;
    }
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Draws an energy field between two posts: the field itself, a thin line at each side and a wider halo. */
void energy_field_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up, side, k;
    vu0_q a, b, c;
    f32 scroll;
    s32 period;

    gs_set_texture_pal(&D_L00_00222350, 0x4D);
    up = vars->post->basis[2];
    k = vu0_load_x(vars->size);
    up = vu0_scale_xyz(up, k);
    side = vars->post->basis[1];
    side = vu0_scale_xyz(side, k);
    a = vu0_add_xyz(vars->post->position, up);
    D_L00_00222350.corners[0] = vu0_add_xyz(a, side);
    D_L00_00222350.corners[1] = vu0_sub_xyz(a, side);
    a = vars->post->position;
    D_L00_00222350.corners[2] = vu0_add_xyz(a, side);
    D_L00_00222350.corners[3] = vu0_sub_xyz(a, side);
    period = 150;
    scroll = (f32)(game_frame_count % period) / (f32)period;
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    if (current_level == 5 || current_level == 25 || current_level == 45 || current_level == 65) {
        set_colors(0xA0100402);
    } else {
        set_colors(0xBF100402);
    }
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture_pal(&D_L00_00222350, 0xD);
    a = vu0_add_xyz(vars->post->position, up);
    b = wider(side);
    D_L00_00222350.corners[0] = vu0_add_xyz(a, side);
    D_L00_00222350.corners[1] = vu0_add_xyz(a, b);
    a = vars->post->position;
    D_L00_00222350.corners[2] = vu0_add_xyz(a, side);
    D_L00_00222350.corners[3] = vu0_add_xyz(a, b);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture_pal(&D_L00_00222350, 0xD);
    a = vu0_add_xyz(vars->post->position, up);
    b = wider(side);
    D_L00_00222350.corners[0] = vu0_sub_xyz(a, side);
    D_L00_00222350.corners[1] = vu0_sub_xyz(a, b);
    a = vars->post->position;
    D_L00_00222350.corners[2] = vu0_sub_xyz(a, side);
    D_L00_00222350.corners[3] = vu0_sub_xyz(a, b);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 3), 0.0f, scroll);
    draw(entry(quad_uv_table, 4), 0.0f, scroll);

    gs_set_texture_pal(&D_L00_00222350, 0xD);
    c = wider(up);
    b = wider(side);
    a = vu0_add_xyz(vars->post->position, c);
    D_L00_00222350.corners[0] = vu0_add_xyz(a, b);
    D_L00_00222350.corners[1] = vu0_sub_xyz(a, b);
    a = vu0_add_xyz(vars->post->position, up);
    D_L00_00222350.corners[2] = vu0_add_xyz(a, b);
    D_L00_00222350.corners[3] = vu0_sub_xyz(a, b);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    set_colors(0xFFFF4005);
    draw(entry(quad_uv_table, 1), 0.0f, scroll);
    draw(entry(quad_uv_table, 6), 0.0f, scroll);
}
