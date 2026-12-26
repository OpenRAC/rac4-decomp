/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x14];
    f32 fade;
    u8 pad18[8];
    vu0_q pos;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern u8 quad_corners[8];
extern u8 D_00222428[8];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern s32 font_get_line_metrics_level(s32, s32, f32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, f32, s32, s32, s32);

/* Sets m to the unit matrix, from its last row up. */
static __inline__ void unit(vu0_q *m) {
    vu0_q a = vu0_copy(vu0_unit_r()), b, c, d;

    m[3] = a;
    b = vu0_rotate_lanes(a);
    m[2] = b;
    c = vu0_rotate_lanes(b);
    m[1] = c;
    d = vu0_rotate_lanes(c);
    m[0] = d;
}

/* Draws a black cone under the moby's stored point, fading in while the fade value is below 1. */
void light_cone_draw_shadow(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    vu0_q wide;
    s32 color;

    wide = vu0_const_x(0x40B00000);
    unit(m);
    m[0] = vu0_scale_xyz(m[0], wide);
    m[1] = vu0_scale_xyz(m[1], wide);
    m[2] = vu0_scale_xyz(m[2], vu0_const_x(0x41980000));
    m[3] = vu0_add_xyz(vars->pos, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xC18D999A, 0x3F800000)));
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gs_set_texture(quad_corners, 0x16);
    color = (s32)0xFF000000;
    if (vars->fade < 1.0f) {
        color = font_get_line_metrics_level((s32)0x80000000, (s32)0xFF000000, vars->fade);
    }
    draw_disc_rim_band(D_00222428, m, color, color, 0.0f, 0.0f, 1.0f, 0x10, 0, 1);
}
