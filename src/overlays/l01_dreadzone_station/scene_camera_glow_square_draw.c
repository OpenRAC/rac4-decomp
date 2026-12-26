/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} GlowQuad;

typedef struct {
    GlowQuad quad;
    vu0_q corners[4];
} Glow;

extern u8 quad_corners[4];
extern s32 D_00220438;
extern vu0_q camera_basis[];

extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gfx_draw_textured_quad(void *, GlowQuad *, vu0_q *, s32);
extern void quad_set_texture_state(GlowQuad *, s32, s32, s32);
extern void camera_spark_draw(void);

/* Draws a glowing square a little in front of the camera: its four corners are scaled, stretched in y and turned with the camera. The corners stand
 * right behind the quad in the frame. */
void scene_camera_glow_square_draw(void) {
    Glow glow;
    vu0_q origin, scale, offset;
    vu0_q right, up, down, left;
    f32 zero, ten;
    s32 i, n;

    scale = vu0_const_x(0x3D088889);
    for (n = 3; n != -1; n--) {
    }
    gs_set_texture(quad_corners, 0x1C);
    quad_set_texture_state(&glow.quad, 0x1C, 1, 0x40);
    glow.quad.color[0] = glow.quad.color[1] = glow.quad.color[2] = glow.quad.color[3] = 0x50106010;
    offset = vu0_pack(vu0_pair_const(0x3DCCCCCD, 0), vu0_pair_const(0, 0));
    up = vu0_pair_const_q(0, 0x3F800000);
    right = vu0_pair_const_q(0x3F800000, 0);
    left = vu0_pair_const_q(0xBF800000, 0);
    down = vu0_pair_const_q(0, 0xBF800000);
    glow.corners[0] = vu0_join(up, right);
    glow.corners[1] = vu0_join(up, left);
    glow.corners[2] = vu0_join(down, right);
    glow.corners[3] = vu0_join(down, left);
    offset = vu0_turn(offset, camera_basis);
    origin = vu0_add_xyz(camera_basis[-2], offset);
    for (i = 0; i < 4; i++) {
        ((vu0_q *)(&glow.quad + 1))[i] = vu0_scale_xyz(((vu0_q *)(&glow.quad + 1))[i], vu0_from_quad(scale));
        ((vu0_q *)(&glow.quad + 1))[i] = vu0_set_y(((vu0_q *)(&glow.quad + 1))[i], vu0_float_here(vu0_read_y(((vu0_q *)(&glow.quad + 1))[i]) * 1.3f));
        ((vu0_q *)(&glow.quad + 1))[i] = vu0_turn(((vu0_q *)(&glow.quad + 1))[i], camera_basis);
        glow.quad.v[i] = vu0_add_xyz(origin, ((vu0_q *)(&glow.quad + 1))[i]);
        glow.quad.v[i] = vu0_set_w(glow.quad.v[i], vu0_w_const(0x3F80));
    }
    D_00220438 |= 1;
    zero = 0.0f;
    ten = 10.0f;
    glow.quad.uv[1] = zero;
    glow.quad.uv[3] = ten;
    glow.quad.uv[5] = zero;
    glow.quad.uv[7] = ten;
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gfx_draw_textured_quad(quad_corners, &glow.quad, 0, 0);
    camera_spark_draw();
}
