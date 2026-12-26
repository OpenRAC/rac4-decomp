#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 screen_info[];
extern s32 progressive_scan;
extern s32 *hero_count_ptr;
extern s32 quad_corners;
s32 screen_frame_overlay_texture = -7;
s32 D_0022101C = 0x1EC;
s32 D_00221020 = 0x1B0;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gs_draw_rotated_sprite(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s64, u64);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, s64, u64);

/* Draws the turning frame round the screen (two rings of four corners each), and the corner shades and the
 * backdrop in the first game mode. */
void screen_frame_overlay_draw(u8 *moby) {
    s32 width = screen_info[0];
    s32 height = screen_info[1];
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 half_width;
    f32 half_height;
    f32 spread;
    f32 turn;
    f32 inset;
    s32 cx;
    s32 cy;
    s32 size;
    s32 x;
    s32 y;
    u64 tex;

    if (progressive_scan != 0) {
        screen_frame_overlay_texture = -1;
        D_0022101C = 0xEC;
        D_00221020 = 0xF0;
    }
    half_width = (f32)width * 0.5f;
    half_height = (f32)height * 0.5f;
    gs_set_blend_mode(&quad_corners, 2, 2, 1);
    cx = half_width;
    cy = half_height;
    tex = texture_cache_get_tex0(0x46, 1);
    spread = half_width - half_height;
    x = (s32)spread;
    y = 0;
    gs_draw_rotated_sprite(cx, cy, x, y, cy, cy, 0, 0, 0.0f, 0x40, 0x40, (s32)0x80101055, tex);
    x = cx;
    gs_draw_rotated_sprite(cx, cy, x, y, cy, cy, 0, 0, 4.712389f, 0x40, 0x40, (s32)0x80101055, tex);
    x = (s32)spread;
    y = cy;
    gs_draw_rotated_sprite(cx, cy, x, y, cy, cy, 0, 0, 1.5707964f, 0x40, 0x40, (s32)0x80101055, tex);
    x = cx;
    gs_draw_rotated_sprite(cx, cy, x, y, cy, cy, 0, 0, 3.1415927f, 0x40, 0x40, (s32)0x80101055, tex);
    tex = texture_cache_get_tex0(0x44, 1);
    turn = *(f32 *)(vars + 0xC) * 1.5707964f * 0.8f;
    inset = half_height * 0.7f;
    size = inset;
    half_height -= inset;
    half_width -= inset;
    x = (s32)half_width;
    y = (s32)half_height;
    gs_draw_rotated_sprite(cx, cy, x, y, size, size, 0, 0, turn + 0.0f, 0x40, 0x40, (s32)0x801080FF, tex);
    x = cx;
    gs_draw_rotated_sprite(cx, cy, x, y, size, size, 0, 0, turn + 4.712389f, 0x40, 0x40, (s32)0x801080FF, tex);
    x = (s32)half_width;
    y = cy;
    gs_draw_rotated_sprite(cx, cy, x, y, size, size, 0, 0, turn + 1.5707964f, 0x40, 0x40, (s32)0x801080FF, tex);
    x = cx;
    gs_draw_rotated_sprite(cx, cy, x, y, size, size, 0, 0, turn + 3.1415927f, 0x40, 0x40, (s32)0x801080FF, tex);
    if (hero_count_ptr[0] == 1) {
        u64 shade;

        gs_set_blend_mode(&quad_corners, 8, 1, 1);
        shade = texture_cache_get_tex0(0x42, 1);
        gfx_draw_sprite(0, 0, cx, cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        gfx_draw_sprite(width, 0, -cx, cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        gfx_draw_sprite(0, height, cx, -cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        gfx_draw_sprite(width, height, -cx, -cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        gs_set_blend_mode(&quad_corners, 0xA, 1, 1);
        gfx_draw_sprite(0, 0, width, height, 0xA, 8, D_0022101C, D_00221020, 0x7F7F7F7F, texture_cache_get_tex0(screen_frame_overlay_texture, 1));
    }
}
