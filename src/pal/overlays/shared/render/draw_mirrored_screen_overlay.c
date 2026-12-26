#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 progressive_scan;
extern s32 quad_corners;
s32 mirrored_overlay_quarter_texture = 0;
s32 mirrored_overlay_sprite_color = 0;
s32 mirrored_overlay_quarter_blend_a = 0;
s32 mirrored_overlay_quarter_blend_b = 0;
s32 mirrored_overlay_quarter_blend_c = 0;
s32 mirrored_overlay_quarter_blend_d = 0;
s32 mirrored_overlay_sprite_blend_a = 0;
s32 mirrored_overlay_sprite_blend_b = 0;
s32 mirrored_overlay_sprite_blend_c = 0;
s32 mirrored_overlay_sprite_blend_d = 0;
s32 D_L01_002211D8 = 0;
s32 D_002211DC = 0;
s32 D_002211E0 = 0;
s32 D_002211E4 = 0;
s32 mirrored_overlay_sprite_texture = 0;
extern void gs_alpha_blend_state_add_mp_menu(void);
extern void gs_set_register_cached_pal(void *, s32, s64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws a texture over the whole screen as four mirrored quarters at the given alpha, then draws
   one more full-screen sprite with its own blend settings. The first two arguments are not used. */
void draw_mirrored_screen_overlay(s32 arg0, s32 arg1, s32 alpha) {
    u64 texture;
    u64 color;

    gs_alpha_blend_state_add_mp_menu();
    if (progressive_scan != 0) {
        mirrored_overlay_sprite_texture = -1;
        D_002211E0 = 0xEC;
        D_002211E4 = 0xF0;
    }
    gs_set_register_cached_pal(&quad_corners, 0x47, 0x513F1, 0);
    gs_set_register_cached_pal(&quad_corners, 0x42, mirrored_overlay_quarter_blend_a | ((s64)mirrored_overlay_quarter_blend_b << 2) | ((s64)mirrored_overlay_quarter_blend_c << 4) | ((s64)mirrored_overlay_quarter_blend_d << 6) | 0x8000000000LL, 0);
    texture = texture_cache_get_tex0(mirrored_overlay_quarter_texture, 1);
    color = (alpha << 24) | 0x7F7F7F;
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gs_set_register_cached_pal(&quad_corners, 0x42, mirrored_overlay_quarter_blend_a | ((s64)mirrored_overlay_quarter_blend_b << 2) | ((s64)mirrored_overlay_quarter_blend_c << 4) | ((s64)mirrored_overlay_quarter_blend_d << 6) | 0x8000000000LL, 0);
    gs_set_register_cached_pal(&quad_corners, 0x42, mirrored_overlay_sprite_blend_a | ((s64)mirrored_overlay_sprite_blend_b << 2) | ((s64)mirrored_overlay_sprite_blend_c << 4) | ((s64)mirrored_overlay_sprite_blend_d << 6) | 0x8000000000LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, D_L01_002211D8, D_002211DC, D_002211E0, D_002211E4, mirrored_overlay_sprite_color, texture_cache_get_tex0(mirrored_overlay_sprite_texture, 1));
}
