#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"
extern Display display_settings;

extern s32 progressive_scan;
extern s32 quad_corners;
s32 D_00221100 = 0;
s32 D_00221104 = 0;
s32 D_00221108 = 0;
s32 D_0022110C = 0;
s32 D_00221110 = 0;
s32 D_00221114 = 0;
s32 D_00221118 = 0;
s32 D_0022111C = 0;
s32 D_00221120 = 0;
s32 D_00221124 = 0;
s32 D_00221128 = 0;
s32 D_0022112C = 0;
s32 D_00221130 = 0;
s32 D_00221134 = 0;
s32 D_00221138 = 0;
extern void func_L00_006794C8(void);
extern void gs_set_register_cached(void *, s32, s64, s32);
extern u64 func_00448F98(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

/* Draws a texture over the whole screen as four mirrored quarters at the given alpha, then draws
   one more full-screen sprite with its own blend settings. The first two arguments are not used. */
void func_L01_00420FB8(s32 arg0, s32 arg1, s32 alpha) {
    u64 texture;
    u64 color;

    func_L00_006794C8();
    if (progressive_scan != 0) {
        D_00221138 = -1;
        D_00221130 = 0xEC;
        D_00221134 = 0xF0;
    }
    gs_set_register_cached(&quad_corners, 0x47, 0x513F1, 0);
    gs_set_register_cached(&quad_corners, 0x42, D_00221108 | ((s64)D_0022110C << 2) | ((s64)D_00221110 << 4) | ((s64)D_00221114 << 6) | 0x8000000000LL, 0);
    texture = func_00448F98(D_00221100, 1);
    color = (alpha << 24) | 0x7F7F7F;
    gfx_draw_sprite(0, 0, (s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, 0, -(s32)(display_settings.width * 0.5f), (s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(0, display_settings.height, (s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gfx_draw_sprite(display_settings.width, display_settings.height, -(s32)(display_settings.width * 0.5f), -(s32)(display_settings.height * 0.5f), 0, 0, 0xFF, 0xFF, color, texture);
    gs_set_register_cached(&quad_corners, 0x42, D_00221108 | ((s64)D_0022110C << 2) | ((s64)D_00221110 << 4) | ((s64)D_00221114 << 6) | 0x8000000000LL, 0);
    gs_set_register_cached(&quad_corners, 0x42, D_00221118 | ((s64)D_0022111C << 2) | ((s64)D_00221120 << 4) | ((s64)D_00221124 << 6) | 0x8000000000LL, 0);
    gfx_draw_sprite(0, 0, display_settings.width, display_settings.height, D_00221128, D_0022112C, D_00221130, D_00221134, D_00221104, func_00448F98(D_00221138, 1));
}
