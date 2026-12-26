/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    vu0_q f70[2];
} DriftingQuad;

typedef struct {
    DriftingQuad quad;
    vu0_q corners[4];
} Frame;

extern u8 quad_corners[4];
extern vu0_q camera_basis[];
f32 scene_drifting_quad_depth = 0.1f;
s32 scene_drifting_quad_alpha = 0xC8;
s32 scene_drifting_quad_brightness = 0x78;
f32 scene_drifting_quad_offset = 0.0f;
f32 scene_drifting_quad_speed = 0.03f;
f32 D_0021E270 = 1.3f;
extern f32 rand_range(f32, f32);
extern void gfx_draw_textured_quad(void *, DriftingQuad *, vu0_q *, s32);
extern void quad_set_texture_state(DriftingQuad *, s32, s32, s32);
extern void camera_spark_draw(void);

/* Draws a quad that faces the camera and drifts up and down at random around a place in front of it. */
void scene_drifting_quad_draw(void) {
    Frame f;
    vu0_q centre, spot;
    f32 low, high, step, reach, third, sway;
    u32 color;
    u64 up, side, back, down, zero;
    s32 acc;
    s32 i, n;

    if (scene_drifting_quad_offset > scene_drifting_quad_depth * 0.1f * 2.0f) {
        low = -0.1f;
        high = 0.0f;
    } else {
        high = 0.1f;
        low = -0.1f;
        if (scene_drifting_quad_offset < scene_drifting_quad_depth * -0.1f * 2.0f) {
            low = 0.0f;
        }
    }
    /* The do { } while (0) ends a scheduling region behind the call: without it the first pass of the scheduler puts the loop's -1 before its 3. */
    do {
        step = rand_range(low, high);
    } while (0);
    for (n = 3; n != -1; n--) {
    }
    quad_set_texture_state(&f.quad, -1, 1, 0x80);
    color = (scene_drifting_quad_alpha << 24) | (scene_drifting_quad_brightness << 16) | (scene_drifting_quad_brightness << 8) | scene_drifting_quad_brightness;
    zero = vu0_pair_const(0, 0);
    up = vu0_pair_const(0, 0x3F800000);
    side = vu0_pair_const(0x3F800000, 0);
    spot = vu0_join(vu0_z_and_zero(scene_drifting_quad_depth), zero);
    sway = D_0021E270;
    back = vu0_pair_const(0xBF800000, 0);
    f.corners[0] = vu0_join(up, side);
    down = vu0_pair_const(0, 0xBF800000);
    f.corners[1] = vu0_join(up, back);
    f.corners[2] = vu0_join(down, side);
    f.corners[3] = vu0_join(down, back);
    f.quad.color[0] = f.quad.color[1] = f.quad.color[2] = f.quad.color[3] = color;
    f.quad.uv[0][0] = 0.0f;
    f.quad.uv[0][1] = 0.0f;
    f.quad.uv[1][0] = 0.0f;
    f.quad.uv[1][1] = 1.0f;
    f.quad.uv[2][0] = 1.0f;
    f.quad.uv[2][1] = 0.0f;
    f.quad.uv[3][0] = 1.0f;
    f.quad.uv[3][1] = 1.0f;
    scene_drifting_quad_offset += step * scene_drifting_quad_speed;
    reach = scene_drifting_quad_offset * scene_drifting_quad_depth * 2.0f;
    third = scene_drifting_quad_depth / 3.0f;
    spot = vu0_turn_rows_acc(spot, camera_basis[0], camera_basis[1], camera_basis[2], acc);
    centre = vu0_add_xyz(camera_basis[-2], spot);
    /* The corners stand right behind the quad in the frame. */
    for (i = 0; i < 4; i++) {
        ((vu0_q *)(&f.quad + 1))[i] = vu0_scale_xyz(((vu0_q *)(&f.quad + 1))[i], vu0_float_x(third));
        ((vu0_q *)(&f.quad + 1))[i] = vu0_set_y(((vu0_q *)(&f.quad + 1))[i], vu0_float_x(sway * vu0_read_y(((vu0_q *)(&f.quad + 1))[i])));
        ((vu0_q *)(&f.quad + 1))[i] = vu0_set_y(((vu0_q *)(&f.quad + 1))[i], vu0_float_x(vu0_read_y(((vu0_q *)(&f.quad + 1))[i]) + reach));
        ((vu0_q *)(&f.quad + 1))[i] = vu0_turn_rows_acc(((vu0_q *)(&f.quad + 1))[i], camera_basis[0], camera_basis[1], camera_basis[2], acc);
        f.quad.v[i] = vu0_add_xyz(centre, ((vu0_q *)(&f.quad + 1))[i]);
        f.quad.v[i] = vu0_set_w(f.quad.v[i], vu0_w_bits(0x3F800000));
    }
    gfx_draw_textured_quad(quad_corners, &f.quad, 0, 0);
    camera_spark_draw();
}
