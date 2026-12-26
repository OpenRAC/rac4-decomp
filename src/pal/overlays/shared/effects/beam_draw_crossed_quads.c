/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x20];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0x60];
    f32 left[4][2];
    f32 right[4][2];
} Corners;

extern s32 game_frame_count;
extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern f32 (*quad_uvs)[2];
extern Corners quad_uv_table_ntsc;
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void set_corners(vu0_q a, vu0_q b, vu0_q c, vu0_q d) {
    quad_corners[0] = a;
    quad_corners[1] = b;
    quad_corners[2] = c;
    quad_corners[3] = d;
}

static __inline__ void draw(f32 (*uv)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_uvs[i][0] = uv[i][0] + u;
        quad_uvs[i][1] = uv[i][1] + v;
    }
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}

/* Draws four crossed quads along a beam, each in two halves with a scrolling texture. */
void beam_draw_crossed_quads(Moby *moby, vu0_q from, vu0_q to, f32 width) {
    vu0_q ahead, up, side;
    f32 scroll;
    Corners *uv;
    vu0_q end;
    s32 i, next;

    ahead = vu0_sub_xyz(from, moby->vars->position);
    vu0_normalize(&ahead);
    side = up = join(vu0_pair_const_q(0, 0), vu0_pair_mixed(width, 1.0f));
    side = vu0_cross_xyz(side, ahead, side);
    scroll = (game_frame_count % 150) / 150.0f;
    gs_set_texture_pal(&quad_corners, 0xD);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    quad_colors[0] = 0x80101010;
    quad_colors[1] = 0x40101010;
    quad_colors[2] = 0x40101010;
    quad_colors[3] = 0x00101010;
    end = to;
    uv = &quad_uv_table_ntsc;
    for (i = 0; i < 4; i = next) {
        vu0_q b, c, d;

        d = end;
        next = i + 1;
        d = vu0_lerp_xyz(d, from, vu0_float_x(i * 0.25f));
        b = vu0_add_xyz(d, up);
        c = vu0_sub_xyz(d, side);
        set_corners(vu0_sub_xyz(b, side), b, c, d);
        draw(uv->left, 0.0f, scroll);
        draw(uv->right, 0.0f, scroll);
        b = vu0_sub_xyz(d, up);
        c = vu0_sub_xyz(d, side);
        set_corners(vu0_sub_xyz(b, side), b, c, d);
        draw(uv->left, 0.0f, scroll);
        draw(uv->right, 0.0f, scroll);
        b = vu0_add_xyz(d, up);
        c = vu0_add_xyz(d, side);
        set_corners(vu0_add_xyz(b, side), b, c, d);
        draw(uv->left, 0.0f, scroll);
        draw(uv->right, 0.0f, scroll);
        b = vu0_sub_xyz(d, up);
        c = vu0_add_xyz(d, side);
        set_corners(vu0_add_xyz(b, side), b, c, d);
        draw(uv->left, 0.0f, scroll);
        draw(uv->right, 0.0f, scroll);
    }
}
