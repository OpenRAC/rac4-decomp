/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 word[4];
} Row;

extern vu0_q D_002214F0[];
vu0_q *D_00221500 = D_002214F0;
extern s32 game_frame_count;
extern s32 draw_camera;
extern vu0_q camera_eye_position[];
extern Row flag_glow_colors[];
extern s32 effect_sphere_is_visible(void *, const vu0_q *, f32, f32);
extern u32 color_mix_pal(u32, u32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, f32, s32, s32, s32);

/* Draws the glow at a point of the object, turned to the camera: a still layer in the colour of its kind and a paler one that runs through 17 steps. */
void flag_glow_draw(u8 *moby) {
    vu0_q m[4];
    vu0_q position;
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 step;
    u32 color;
    vu0_q *facing, *across;
    s32 acc;

    if (vars == 0) {
        return;
    }
    position = vu0_turn_point(*D_00221500, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (effect_sphere_is_visible(&draw_camera, &position, (f32)*(s16 *)(moby + 0x32), 1.75f) == -1) {
        return;
    }
    facing = &m[2];
    m[2] = vu0_sub_xyz(position, camera_eye_position[0]);
    m[0] = camera_eye_position[4];
    m[1] = vu0_cross_acc(m[2], m[0], m[2], acc);
    *facing = vu0_resize_at_acc(facing, 0.5f, &acc);
    m[0] = vu0_scale_xyz(m[0], vu0_const_x(0x3FE00000));
    across = &m[1];
    *across = vu0_resize_at_acc(across, 1.75f, &acc);
    m[3] = position;
    tube_draw(&draw_camera, m, 0x16, 0.0f, flag_glow_colors[*(s16 *)(vars + 0x14)].word[2] | 0x28000000, 4, 0);
    step = (f32)(game_frame_count % 17) / 17.0f;
    color = color_mix_pal(flag_glow_colors[*(s16 *)(vars + 0x14)].word[2], 0x505050, 0.5f) | 0x28000000;
    tube_draw(&draw_camera, m, 0x53, step, color, 3, 0);
}
