/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    vu0_q f70[2];
} SparkQuad;

extern u8 quad_corners[4];
extern vu0_q camera_position[5];
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void gfx_draw_textured_quad(void *, SparkQuad *, vu0_q *, s32);
extern void quad_set_texture_state(SparkQuad *, s32, s32, s32);

/* A vector turned by the view's three rows. */
static __inline__ vu0_q turn_view(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;

    r = vu0_turn4_row(v, m[0], m[1], m[2], vu0_unit_r(), acc);
    return r;
}

/* Puts one corner of the spark into the view. */
static __inline__ void place(vu0_q *v, vu0_q *corner, f32 size, f32 stretch, f32 depth, vu0_q pos) {
    vu0_q saved[2];

    *corner = vu0_resize_at_open_in(corner, size, saved);
    *corner = vu0_set_z(*corner, vu0_float_x(stretch * vu0_read_z(*corner)));
    *corner = vu0_set_z(*corner, vu0_float_x(vu0_read_z(*corner) + depth));
    *corner = turn_view(*corner, &camera_position[2]);
    *v = vu0_add_xyz(pos, *corner);
    *v = vu0_set_w(*v, vu0_w_bits(0x3F800000));
}

/* Draws one small spark in front of the view: a quad of random size, depth and spin, its texture in one of three positions. */
void camera_spark_draw(void) {
    SparkQuad quad;
    vu0_q corner[4];
    vu0_q offset;
    vu0_q ahead;
    vu0_q pos;
    vu0_q turned;
    u64 left, right, top, bottom;
    f32 stretch;
    f32 depth;
    f32 size;
    s32 i;
    s32 n;
    u32 tint;

    stretch = rand_range(0.005f, 0.1f);
    depth = rand_range(-0.4f, 0.4f);
    size = rand_range(0.1f, 0.4f);
    for (n = 3; n != -1; n--) {
    }
    quad_set_texture_state(&quad, 0x25, 1, 0x80);
    tint = ((rand_below(20) + 10) << 24) | 0x646464;
    left = vu0_pair_const(0, 0xBF800000);
    top = vu0_pair_const(0x3F800000, 0);
    bottom = vu0_pair_const(0xBF800000, 0);
    right = vu0_pair_const(0, 0x3F800000);
    corner[0] = vu0_pack(left, top);
    corner[1] = vu0_pack(left, bottom);
    corner[2] = vu0_pack(right, top);
    corner[3] = vu0_pack(right, bottom);
    ahead = vu0_pair_const_q(0x3DCCCCCD, 0);
    offset = vu0_join(ahead, vu0_pair_const_q(0, 0));
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = tint;
    switch (rand_below(3)) {
    case 0:
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        break;
    case 1:
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 1.0f;
        quad.uv[1][0] = 1.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 0.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 0.0f;
        break;
    case 2:
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 1.0f;
        quad.uv[1][1] = 0.0f;
        quad.uv[2][0] = 0.0f;
        quad.uv[2][1] = 1.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        break;
    }
    turned = turn_view(offset, &camera_position[2]);
    pos = camera_position[0];
    pos = vu0_add_xyz(pos, turned);
    for (i = 0; i < 4; i++) {
        place(&quad.v[i], &corner[i], size, stretch, depth, pos);
    }
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
