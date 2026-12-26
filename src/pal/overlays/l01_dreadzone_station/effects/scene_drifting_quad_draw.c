/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    vu0_q f70[2];
} DriftingQuad;

extern u8 quad_corners[4];
extern vu0_q camera_position[5];
extern f32 rand_range_pal(f32, f32);
extern void gfx_draw_textured_quad(void *, DriftingQuad *, vu0_q *, s32);
extern void quad_set_texture_state(DriftingQuad *, s32, s32, s32);
extern void camera_spark_draw(void);
f32 D_L01_0021E2DC = 0.1f;
f32 D_L01_0021E2E0 = 0.0f;
s32 D_L01_0021E2E4 = 200;
s32 D_L01_0021E2E8 = 120;
f32 D_L01_0021E2EC = 0.03f;
f32 D_L01_0021E2F0 = 1.3f;

/* A vector turned by the view's three rows. */
static __inline__ vu0_q turn_view(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;

    r = vu0_turn4_row(v, m[0], m[1], m[2], vu0_unit_r(), acc);
    return r;
}

/* Puts one corner of the picture into the view. */
static __inline__ void place(vu0_q *v, vu0_q *corner, vu0_q size, f32 stretch, f32 lift, vu0_q pos) {
    *corner = vu0_scale_xyz(*corner, size);
    *corner = vu0_set_y(*corner, vu0_float_x(stretch * vu0_read_y(*corner)));
    *corner = vu0_set_y(*corner, vu0_float_x(vu0_read_y(*corner) + lift));
    *corner = turn_view(*corner, &camera_position[2]);
    *v = vu0_add_xyz(pos, *corner);
    *v = vu0_set_w(*v, vu0_w_bits(0x3F800000));
}

/* Draws a picture in front of the view that wanders up and down at random, and the spark on it. */
void scene_drifting_quad_draw(void) {
    DriftingQuad quad;
    vu0_q corner[4];
    vu0_q offset, pos, turned, xy, size;
    u64 left, right, top, bottom;
    f32 drift, lift;
    s32 i, n;

    if (D_L01_0021E2DC * 0.1f * 2.0f < D_L01_0021E2E0) {
        drift = rand_range_pal(-0.1f, 0.0f);
    } else if (D_L01_0021E2E0 < D_L01_0021E2DC * -0.1f * 2.0f) {
        drift = rand_range_pal(0.0f, 0.1f);
    } else {
        drift = rand_range_pal(-0.1f, 0.1f);
    }
    for (n = 3; n != -1; n--) {
    }
    quad_set_texture_state(&quad, -1, 1, 0x80);


    left = vu0_pair_const(0, 0x3F800000);
    top = vu0_pair_const(0x3F800000, 0);
    bottom = vu0_pair_const(0xBF800000, 0);
    right = vu0_pair_const(0, 0xBF800000);
    corner[0] = vu0_pack(left, top);
    corner[1] = vu0_pack(left, bottom);
    corner[2] = vu0_pack(right, top);
    corner[3] = vu0_pack(right, bottom);
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] =
        (D_L01_0021E2E4 << 24) | (D_L01_0021E2E8 << 16) | (D_L01_0021E2E8 << 8) | D_L01_0021E2E8;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    xy = vu0_z_and_zero(D_L01_0021E2DC);
    offset = vu0_join(xy, vu0_pair_const_q(0, 0));
    D_L01_0021E2E0 += drift * D_L01_0021E2EC;
    turned = turn_view(offset, &camera_position[2]);
    pos = camera_position[0];
    pos = vu0_add_xyz(pos, turned);
    lift = D_L01_0021E2E0 * D_L01_0021E2DC * 2.0f;
    size = vu0_float_x(D_L01_0021E2DC / 3.0f);
    for (i = 0; i < 4; i++) {
        place(&quad.v[i], &corner[i], size, D_L01_0021E2F0, lift, pos);
    }
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    camera_spark_draw();
}
