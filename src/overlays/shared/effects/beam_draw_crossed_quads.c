/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
extern vu0_q *D_00222910;
extern u32 *D_00222914;
extern f32 (*D_00222918)[2];
extern Corners quad_uv_table;
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void set_corners(vu0_q a, vu0_q b, vu0_q c, vu0_q d) {
    D_00222910[0] = a;
    D_00222910[1] = b;
    D_00222910[2] = c;
    D_00222910[3] = d;
}

static __inline__ void draw(f32 (*uv)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222918[i][0] = uv[i][0] + u;
        D_00222918[i][1] = uv[i][1] + v;
    }
    draw_buffers_submit_quad(&D_00222910, 1);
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
    scroll = (game_frame_count % 180) / 180.0f;
    gs_set_texture(&D_00222910, 0xD);
    gs_set_blend_mode(&D_00222910, 1, 1, 1);
    D_00222914[0] = 0x80101010;
    D_00222914[1] = 0x40101010;
    D_00222914[2] = 0x40101010;
    D_00222914[3] = 0x00101010;
    end = to;
    uv = &quad_uv_table;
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
