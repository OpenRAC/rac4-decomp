/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 draw_camera;
extern f32 angle_wrap_floor(f32);
extern f32 math_sin(f32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void tube_draw(s32 *, vu0_q *, s32, f32, s32, s32, s32);
extern void drone_draw_glow_ribbons(u8 *);

/* Draws the two pulsing glow layers of the object: size and colour follow a sine that runs on every frame. */
void drone_draw_pulsing_glow(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q m[4];
    vu0_q size;
    f32 wave, level;
    f32 radius;
    f32 fade;
    u32 color;

    if (*(s32 *)(vars + 0x8A8) != 0) {
        drone_draw_glow_ribbons(moby);
    }
    radius = 0.65f;
    fade = 1.0f;
    *(f32 *)(vars + 0x8A4) += 0.08f;
    wave = math_sin(angle_wrap_floor(*(f32 *)(vars + 0x8A4)));
    level = 20.0f;
    level = 40.0f - wave * level;
    color = ((u32)(u8)(0xFF - (s32)level) << 24) | 0x1020FF;
    level = 80.0f - wave * 40.0f;
    color = (0xFF - (s32)level) | (color & 0xFFFFFF00);
    radius += wave * 0.055f;
    size = vu0_float_x(radius * *(f32 *)(vars + 0x8A0));
    moby_joint_world_matrix(moby, 1, m);
    m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(m[0], vu0_const_x(0xBF000000)));
    m[0] = vu0_scale_xyz(m[0], size);
    m[1] = vu0_scale_xyz(m[1], size);
    m[2] = vu0_scale_xyz(m[2], size);
    tube_draw(&draw_camera, m, 0x16, fade, color, 10, 1);
    moby_joint_world_matrix(moby, 0, m);
    m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(m[0], vu0_const_x(0x3F000000)));
    m[0] = vu0_scale_xyz(m[0], size);
    m[1] = vu0_scale_xyz(m[1], size);
    m[2] = vu0_scale_xyz(m[2], size);
    tube_draw(&draw_camera, m, 0x16, fade, color, 10, 1);
}
