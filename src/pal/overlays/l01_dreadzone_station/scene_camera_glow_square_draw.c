/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    vu0_q f70[2];
} GlowQuad;

extern s32 D_002204F8;
extern u8 quad_corners[4];
extern vu0_q camera_position[5];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void gfx_draw_textured_quad(void *, GlowQuad *, vu0_q *, s32);
extern void camera_spark_draw(void);
extern void quad_set_texture_state(GlowQuad *, s32, s32, s32);

/* Puts one corner of the picture into the view. */
static __inline__ void place(vu0_q *v, vu0_q *corner, vu0_q size, vu0_q pos) {
    *corner = vu0_scale_xyz(*corner, size);
    *corner = vu0_set_y(*corner, vu0_float_x(vu0_read_y(*corner) * 1.3f));
    *corner = vu0_turn(*corner, &camera_position[2]);
    *v = vu0_add_xyz(pos, *corner);
    *v = vu0_set_w(*v, vu0_w_bits(0x3F800000));
}

/* Draws one picture right in front of the view, repeated ten times down its height. */
void scene_camera_glow_square_draw(void) {
    GlowQuad quad;
    vu0_q corner[4];
    vu0_q ahead;
    vu0_q offset;
    vu0_q pos;
    vu0_q turned;
    vu0_q left, right, top, bottom;
    s32 i;
    s32 n;

    for (n = 3; n != -1; n--) {
    }
    gs_set_texture_pal(quad_corners, 0x1C);
    quad_set_texture_state(&quad, 0x1C, 1, 0x40);
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x50106010;
    ahead = vu0_pair_const_q(0x3DCCCCCD, 0);
    offset = vu0_join(ahead, vu0_pair_const_q(0, 0));
    right = vu0_pair_const_q(0, 0x3F800000);
    top = vu0_pair_const_q(0x3F800000, 0);
    bottom = vu0_pair_const_q(0xBF800000, 0);
    left = vu0_pair_const_q(0, 0xBF800000);
    corner[0] = vu0_join(right, top);
    corner[1] = vu0_join(right, bottom);
    corner[2] = vu0_join(left, top);
    corner[3] = vu0_join(left, bottom);
    turned = vu0_turn(offset, &camera_position[2]);
    pos = camera_position[0];
    pos = vu0_add_xyz(pos, turned);
    for (i = 0; i < 4; i++) {
        place(&quad.v[i], &corner[i], vu0_const_x(0x3D088889), pos);
    }
    quad.uv[2][1] = quad.uv[0][1] = 0.0f;
    quad.uv[3][1] = quad.uv[1][1] = 10.0f;
    D_002204F8 |= 1;
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    camera_spark_draw();
}
