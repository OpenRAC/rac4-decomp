/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x14];
    f32 brightness;
    u8 pad18[8];
    vu0_q position;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 quad_corners[2];
extern s32 D_002224A8[2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern s32 func_L07_00533308(s32, s32, f32);
extern void draw_disc_rim_band(void *, vu0_q *, s32, s32, f32, f32, f32, s32, s32, s32);

static __inline__ vu0_q unit_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void unit_matrix(vu0_q *matrix) {
    vu0_q w, x, y, z;

    w = unit_w();
    matrix[3] = w;
    z = vu0_rotate_lanes(w);
    matrix[2] = z;
    y = vu0_rotate_lanes(z);
    matrix[1] = y;
    x = vu0_rotate_lanes(y);
    matrix[0] = x;
}

/* Draws a black cone under the moby's stored point, fading in while the fade value is below 1. */
void light_cone_draw_shadow(Moby *moby) {
    vu0_q m[4];
    Vars *vars = moby->vars;
    vu0_q side;
    s32 color;

    unit_matrix(m);
    side = vu0_lit_x(5.5f);
    m[0] = vu0_scale_xyz(m[0], side);
    m[1] = vu0_scale_xyz(m[1], side);
    m[2] = vu0_scale_xyz(m[2], vu0_lit_x(19.0f));
    m[3] = vu0_add_xyz(vars->position, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xC18D999A, 0x3F800000)));
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gs_set_texture_pal(quad_corners, 22);
    color = 0xFF000000;
    if (vars->brightness < 1.0f) {
        color = func_L07_00533308(0x80000000, 0xFF000000, vars->brightness);
    }
    draw_disc_rim_band(D_002224A8, m, color, color, 0.0f, 0.0f, 1.0f, 16, 0, 1);
}
