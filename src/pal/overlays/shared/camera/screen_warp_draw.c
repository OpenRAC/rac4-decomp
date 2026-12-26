#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 progressive_scan;
extern s32 quad_corners;
s32 screen_warp_overlay_texture_width = 0;
s32 screen_warp_overlay_texture_height = 0;
s32 screen_warp_overlay_texture_id = 0;
extern void gs_alpha_blend_state_add_mp_menu(void);
extern void gs_set_register_cached_pal(void *, s32, s64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws the screen warp: copies the frame back as four mirrored quarters, then blends a
   full-screen texture over it. */
void screen_warp_draw(void) {
    u64 texture;
    u64 color;

    gs_alpha_blend_state_add_mp_menu();
    if (progressive_scan != 0) {
        screen_warp_overlay_texture_id = -1;
        screen_warp_overlay_texture_width = 0xEC;
        screen_warp_overlay_texture_height = 0xF0;
    }
    gs_set_register_cached_pal(&quad_corners, 0x47, 0x513F1, 0);
    color = 0x647F7F7F;
    gs_set_register_cached_pal(&quad_corners, 0x42, 0x800000006ALL, 0);
    texture = texture_cache_get_tex0(0x42, 1);
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gs_set_register_cached_pal(&quad_corners, 0x42, 0x800000006ALL, 0);
    gs_set_register_cached_pal(&quad_corners, 0x42, 0x8000000054LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, 10, 8, screen_warp_overlay_texture_width, screen_warp_overlay_texture_height, 0x7F6F6F6F, texture_cache_get_tex0(screen_warp_overlay_texture_id, 1));
}
