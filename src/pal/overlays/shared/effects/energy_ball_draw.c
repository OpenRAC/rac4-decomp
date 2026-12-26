#include "common.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

f32 energy_ball_first_sprite_angle = 0.0f;
f32 energy_ball_second_sprite_angle = 1.5707964f;
f32 energy_ball_third_sprite_angle = 3.1415927f;
f32 energy_ball_first_glow_angle = 0.0f;
f32 energy_ball_second_glow_angle = 0.0f;
f32 energy_ball_third_glow_angle = 0.0f;

extern s32 draw_camera;

extern f32 rand_range(f32 low, f32 high);
extern f32 angle_add_pal(f32 angle, f32 step);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void draw_two_layer_billboard(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);

/* Draws a glowing ball at the moby from spinning billboards and sprites, sized by the float at
   +0x18 of its data. The six spin angles advance by random steps each call. */
void energy_ball_draw(u8 *moby) {
    const f32 *vars = (const f32 *)((PalObject *)moby)->data;
    const f32 *position = (const f32 *)(moby + 0x10);

    energy_ball_first_sprite_angle = angle_add_pal(energy_ball_first_sprite_angle, rand_range(-1.0f, -2.0f) * 0.017453292f);
    energy_ball_first_glow_angle = angle_add_pal(energy_ball_first_glow_angle, rand_range(-2.0f, -4.0f) * 0.017453292f);
    energy_ball_second_sprite_angle = angle_add_pal(energy_ball_second_sprite_angle, rand_range(-1.0f, -3.0f) * 0.017453292f);
    energy_ball_second_glow_angle = angle_add_pal(energy_ball_second_glow_angle, rand_range(-3.0f, -5.0f) * 0.017453292f);
    energy_ball_third_sprite_angle = angle_add_pal(energy_ball_third_sprite_angle, rand_range(-1.0f, -3.0f) * 0.017453292f);
    energy_ball_third_glow_angle = angle_add_pal(energy_ball_third_glow_angle, rand_range(-1.0f, -4.0f) * 0.017453292f);

    draw_billboard(position, 0x49, 0x7F400505, 0, vars[6] * 1.2f * 2.0f, 0.01f, energy_ball_second_glow_angle);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars[6] * 1.1f * 2.0f, 0.01f, -energy_ball_third_glow_angle);
    draw_billboard(position, 0x49, 0x7F400505, 0, vars[6] * 0.9f * 2.0f, 0.01f, energy_ball_first_glow_angle);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars[6] * 2.0f, 0.01f, -energy_ball_first_glow_angle);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars[6] * 1.2f * 2.0f, 0.01f, -energy_ball_second_glow_angle);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars[6] * 1.1f * 2.0f, 0.01f, energy_ball_third_glow_angle);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars[6] * 0.9f * 2.0f, 0.01f, -energy_ball_first_glow_angle);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars[6] * 2.0f, 0.01f, energy_ball_first_glow_angle);

    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x35FF0032, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, energy_ball_first_sprite_angle, -energy_ball_first_glow_angle, 0.0f, 0);
    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x35804020, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, -energy_ball_second_sprite_angle, energy_ball_second_glow_angle, 0.05f, 0);
    draw_two_layer_billboard(&draw_camera, position, 0x47, 0x48, 0x357F2020, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, energy_ball_third_sprite_angle, -energy_ball_third_glow_angle, 0.1f, 0);
}
