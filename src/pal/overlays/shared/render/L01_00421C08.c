#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern s32 progressive_scan;
extern s32 quad_corners;
s32 D_L01_002211B0 = 0;
s32 D_L01_002211B4 = 0;
s32 D_L01_002211B8 = 0;
s32 D_002211BC = 0;
s32 D_002211C0 = 0;
s32 D_002211C4 = 0;
s32 D_L01_002211C8 = 0;
s32 D_L01_002211CC = 0;
s32 D_L01_002211D0 = 0;
s32 D_L01_002211D4 = 0;
s32 D_L01_002211D8 = 0;
s32 D_002211DC = 0;
s32 D_002211E0 = 0;
s32 D_002211E4 = 0;
s32 D_002211E8 = 0;
extern void func_L00_0067CB38(void);
extern void func_0044E528(void *, s32, s64, s32);
extern u64 func_004495D8(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws a texture over the whole screen as four mirrored quarters at the given alpha, then draws
   one more full-screen sprite with its own blend settings. The first two arguments are not used. */
void func_L01_00421C08(s32 arg0, s32 arg1, s32 alpha) {
    u64 texture;
    u64 color;

    func_L00_0067CB38();
    if (progressive_scan != 0) {
        D_002211E8 = -1;
        D_002211E0 = 0xEC;
        D_002211E4 = 0xF0;
    }
    func_0044E528(&quad_corners, 0x47, 0x513F1, 0);
    func_0044E528(&quad_corners, 0x42, D_L01_002211B8 | ((s64)D_002211BC << 2) | ((s64)D_002211C0 << 4) | ((s64)D_002211C4 << 6) | 0x8000000000LL, 0);
    texture = func_004495D8(D_L01_002211B0, 1);
    color = (alpha << 24) | 0x7F7F7F;
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    func_0044E528(&quad_corners, 0x42, D_L01_002211B8 | ((s64)D_002211BC << 2) | ((s64)D_002211C0 << 4) | ((s64)D_002211C4 << 6) | 0x8000000000LL, 0);
    func_0044E528(&quad_corners, 0x42, D_L01_002211C8 | ((s64)D_L01_002211CC << 2) | ((s64)D_L01_002211D0 << 4) | ((s64)D_L01_002211D4 << 6) | 0x8000000000LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, D_L01_002211D8, D_002211DC, D_002211E0, D_002211E4, D_L01_002211B4, func_004495D8(D_002211E8, 1));
}
