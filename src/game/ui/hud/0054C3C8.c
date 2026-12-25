#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
f32 D_00220F84 = 0.0f;
f32 D_00220F88 = -1.0f;
f32 D_00220F8C = 0.25f;
f32 D_00220F90 = 0.25f;
f32 D_00220F94 = 0.5f;
f32 D_00220F98 = 0.5f;
f32 D_00220F9C = 0.5f;
f32 D_00220FA0 = 0.45f;
f32 D_00220FA4 = 0.1f;
f32 D_002220F4 = 0.0f;
s32 D_002220F8 = 0;
extern f32 D_00355DB4[];
extern s32 frame_counter[2];

extern void func_004E7990(s32, u64, s32);
extern u64 func_00448F98(s32, s32);
extern void draw_sprite_float(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);
extern void func_00449BF8(s32, s32, s32, s32);
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, f32, s32, s32, u64);

/* Draws the splash backdrop: a scrolling four-tile panorama darkened by the splash fade, then the logo and a spinner that turns once every 120 frames. */
void func_0054C3C8(void) {
    f32 display_width = (f32)screen_info[0];
    f32 half_height = (f32)screen_info[1] * 0.5f;
    f32 wrap_width = display_width + display_width;
    double d;
    f32 angle;
    f32 x, y, ww, hh;

    if (D_002220F8 == 0) {
        D_002220F4 = wrap_width;
        D_002220F8 = 1;
    }
    D_00220F84 += D_00220F88;
    D_002220F4 += D_00220F88;
    d = D_00220F84;
    if (d < 0.0) d = -d;
    if (d > wrap_width) D_00220F84 = D_002220F4 + wrap_width;
    d = D_002220F4;
    if (d < 0.0) d = -d;
    if (d > wrap_width) D_002220F4 = D_00220F84 + wrap_width;
    func_004E7990(8, 5, 0);
    func_004E7990(0x42, 0x8000000044UL, 0);
    func_004E7990(0x47, 0x3004B, 0);
    draw_sprite_float(D_00220F84, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2D, 1));
    draw_sprite_float(D_00220F84 + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2C, 1));
    draw_sprite_float(D_00220F84, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2F, 1));
    draw_sprite_float(D_00220F84 + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2E, 1));
    draw_sprite_float(D_002220F4, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2D, 1));
    draw_sprite_float(D_002220F4 + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2C, 1));
    draw_sprite_float(D_002220F4, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2F, 1));
    draw_sprite_float(D_002220F4 + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_00448F98(0x2E, 1));
    func_00449BF8(0, 0, 0, (s32)((D_00355DB4[0] * 0.5f + 0.5f) * 128.0f));
    x = D_00220F8C * (f32)screen_info[0];
    y = D_00220F90 * (f32)screen_info[1];
    ww = D_00220F94 * (f32)screen_info[0];
    hh = D_00220F98 * (f32)screen_info[1];
    draw_sprite_float(x, y, ww, hh, 0, 0, 0x100, 0x100, 0x80D6CBBEUL, func_00448F98(0x30, 1));
    x = D_00220F9C * (f32)screen_info[0] * 16.0f;
    y = D_00220FA0 * (f32)screen_info[1] * 16.0f;
    ww = D_00220FA4 * (f32)screen_info[0] * 16.0f;
    angle = (f32)(frame_counter[0] % 120) * -6.2831855f / 120.0f;
    gfx_draw_rotated_sprite(x, y, ww, ww, angle, 0x80, 0x80, func_00448F98(0x31, 1));
}
