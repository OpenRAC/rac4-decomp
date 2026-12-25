#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern s32 progressive_scan;
extern s32 quad_corners;
s32 D_00222980 = 0;
s32 D_00222984 = 0;
s32 D_00222988 = 0;
extern void func_L00_0067CB38(void);
extern void func_0044E528(void *, s32, s64, s32);
extern u64 func_004495D8(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws the screen warp: copies the frame back as four mirrored quarters, then blends a
   full-screen texture over it. */
void func_L01_00523220(void) {
    u64 texture;
    u64 color;

    func_L00_0067CB38();
    if (progressive_scan != 0) {
        D_00222988 = -1;
        D_00222980 = 0xEC;
        D_00222984 = 0xF0;
    }
    func_0044E528(&quad_corners, 0x47, 0x513F1, 0);
    color = 0x647F7F7F;
    func_0044E528(&quad_corners, 0x42, 0x800000006ALL, 0);
    texture = func_004495D8(0x42, 1);
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    func_0044E528(&quad_corners, 0x42, 0x800000006ALL, 0);
    func_0044E528(&quad_corners, 0x42, 0x8000000054LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, 10, 8, D_00222980, D_00222984, 0x7F6F6F6F, func_004495D8(D_00222988, 1));
}
