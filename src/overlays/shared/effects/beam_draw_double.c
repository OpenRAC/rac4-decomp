/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q m[4];
    u32 color[4];
    f32 uv[4][2];
    s64 f70;
    u64 texture;
    s64 clamp;
    s64 alpha;
} BeamQuad;

typedef struct {
    u8 pad00[0x10];
    vu0_q start;
    vu0_q end;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern vu0_q camera_position;
extern s32 quad_corners;
extern f32 beam_quad_texture_coords[4][2];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, BeamQuad *, vu0_q *, s32);

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a beam between two points as a flat quad that faces the camera, twice, with two textures. The empty loop is the constructor of its four corners. */
void beam_draw_double(Moby *moby) {
    BeamQuad quad;
    Vars *vars = moby->vars;
    vu0_q along, side_start, wide_end, wide_start;
    vu0_q t, side;
    vu0_q saved[2];
    s32 n;
    s32 i;

    for (n = 3; n != -1; n--)
        ;
    along = vu0_sub_xyz(vars->end, vars->start);
    t = vu0_sub_xyz(vars->end, camera_position);
    side_start = vu0_sub_xyz(vars->start, camera_position);
    t = vu0_cross_xyz(t, along, t);
    side = vu0_resize_in(t, 0.3f, saved);
    set_vec(&wide_end, &side);
    side_start = vu0_resize_in(vu0_cross_xyz(side_start, along, side_start), 0.3f, saved);
    set_vec(&wide_start, &side_start);
    quad.texture = texture_cache_get_tex0(0x13, 1);
    quad.f70 = 0;
    quad.clamp = 0xFF9000000260LL;
    quad.alpha = 0x2000000048LL;
    quad.color[3] = 0x60B0FFFF;
    quad.color[2] = 0x60B0FFFF;
    quad.color[1] = 0x60B0FFFF;
    quad.color[0] = 0x60B0FFFF;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = beam_quad_texture_coords[i][0];
        quad.uv[i][1] = beam_quad_texture_coords[i][1];
    }
    quad.m[0] = vu0_sub_xyz(vars->end, wide_end);
    quad.m[1] = vu0_add_xyz(vars->end, wide_end);
    quad.m[2] = vu0_sub_xyz(vars->start, wide_start);
    quad.m[3] = vu0_add_xyz(vars->start, wide_start);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    quad.texture = texture_cache_get_tex0(0x17, 1);
    quad.alpha = 0x8000000048LL;
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
}
