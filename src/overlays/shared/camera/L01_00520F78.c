#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"
extern Display display_settings;

extern s32 progressive_scan;
extern s32 quad_corners;
s32 D_002228D0 = 0;
s32 D_002228D4 = 0;
s32 D_002228D8 = 0;
extern void func_L00_006794C8(void);
extern void gs_set_register_cached(void *, s32, s64, s32);
extern u64 func_00448F98(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws the screen warp: copies the frame back as four mirrored quarters, then blends a
   full-screen texture over it. */
void func_L01_00520F78(void) {
    u64 texture;
    u64 color;

    func_L00_006794C8();
    if (progressive_scan != 0) {
        D_002228D8 = -1;
        D_002228D0 = 0xEC;
        D_002228D4 = 0xF0;
    }
    gs_set_register_cached(&quad_corners, 0x47, 0x513F1, 0);
    color = 0x647F7F7F;
    gs_set_register_cached(&quad_corners, 0x42, 0x800000006ALL, 0);
    texture = func_00448F98(0x42, 1);
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gs_set_register_cached(&quad_corners, 0x42, 0x800000006ALL, 0);
    gs_set_register_cached(&quad_corners, 0x42, 0x8000000054LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, 10, 8, D_002228D0, D_002228D4, 0x7F6F6F6F, func_00448F98(D_002228D8, 1));
}
