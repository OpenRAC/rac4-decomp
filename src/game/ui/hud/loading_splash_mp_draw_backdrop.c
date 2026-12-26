#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
f32 loading_backdrop_scroll_x = 0.0f;
f32 loading_backdrop_scroll_speed = -1.0f;
f32 loading_logo_left_fraction = 0.25f;
f32 loading_logo_top_fraction = 0.25f;
f32 loading_logo_width_fraction = 0.5f;
f32 loading_logo_height_fraction = 0.5f;
f32 loading_spinner_left_fraction = 0.5f;
f32 loading_spinner_top_fraction = 0.45f;
f32 loading_spinner_size_fraction = 0.1f;
f32 loading_splash_second_scroll_x = 0.0f;
s32 loading_splash_scroll_initialized = 0;
extern f32 loading_splash_fade_amount[];
extern s32 frame_counter[2];

extern void gs_add_register_write(s32, u64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void draw_sprite_float(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);
extern void screen_fill_color(s32, s32, s32, s32);
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, f32, s32, s32, u64);

/* Draws the splash backdrop: a scrolling four-tile panorama darkened by the splash fade, then the logo and a spinner that turns once every 120 frames. */
void loading_splash_mp_draw_backdrop(void) {
    f32 display_width = (f32)screen_info[0];
    f32 half_height = (f32)screen_info[1] * 0.5f;
    f32 wrap_width = display_width + display_width;
    double d;
    f32 angle;
    f32 x, y, ww, hh;

    if (loading_splash_scroll_initialized == 0) {
        loading_splash_second_scroll_x = wrap_width;
        loading_splash_scroll_initialized = 1;
    }
    loading_backdrop_scroll_x += loading_backdrop_scroll_speed;
    loading_splash_second_scroll_x += loading_backdrop_scroll_speed;
    d = loading_backdrop_scroll_x;
    if (d < 0.0) d = -d;
    if (d > wrap_width) loading_backdrop_scroll_x = loading_splash_second_scroll_x + wrap_width;
    d = loading_splash_second_scroll_x;
    if (d < 0.0) d = -d;
    if (d > wrap_width) loading_splash_second_scroll_x = loading_backdrop_scroll_x + wrap_width;
    gs_add_register_write(8, 5, 0);
    gs_add_register_write(0x42, 0x8000000044UL, 0);
    gs_add_register_write(0x47, 0x3004B, 0);
    draw_sprite_float(loading_backdrop_scroll_x, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2D, 1));
    draw_sprite_float(loading_backdrop_scroll_x + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2C, 1));
    draw_sprite_float(loading_backdrop_scroll_x, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2F, 1));
    draw_sprite_float(loading_backdrop_scroll_x + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2E, 1));
    draw_sprite_float(loading_splash_second_scroll_x, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2D, 1));
    draw_sprite_float(loading_splash_second_scroll_x + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2C, 1));
    draw_sprite_float(loading_splash_second_scroll_x, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2F, 1));
    draw_sprite_float(loading_splash_second_scroll_x + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_cache_get_tex0(0x2E, 1));
    screen_fill_color(0, 0, 0, (s32)((loading_splash_fade_amount[0] * 0.5f + 0.5f) * 128.0f));
    x = loading_logo_left_fraction * (f32)screen_info[0];
    y = loading_logo_top_fraction * (f32)screen_info[1];
    ww = loading_logo_width_fraction * (f32)screen_info[0];
    hh = loading_logo_height_fraction * (f32)screen_info[1];
    draw_sprite_float(x, y, ww, hh, 0, 0, 0x100, 0x100, 0x80D6CBBEUL, texture_cache_get_tex0(0x30, 1));
    x = loading_spinner_left_fraction * (f32)screen_info[0] * 16.0f;
    y = loading_spinner_top_fraction * (f32)screen_info[1] * 16.0f;
    ww = loading_spinner_size_fraction * (f32)screen_info[0] * 16.0f;
    angle = (f32)(frame_counter[0] % 120) * -6.2831855f / 120.0f;
    gfx_draw_rotated_sprite(x, y, ww, ww, angle, 0x80, 0x80, texture_cache_get_tex0(0x31, 1));
}
