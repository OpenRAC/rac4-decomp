/* cflags: */
/* C from the PAL source src/pal/game/render/draw_sprite_gradient.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
extern s32 display_list_cursor;
extern s32 D_00221270;
extern s32 gs_state_cache_update(s32, u32, s64);

/* Queues a clamped textured quad with one color for each corner. Returns 0 when it is off
   screen. */
s32 draw_sprite_gradient(s32 u, s32 v, s32 u_width, s32 v_height, u64 *colors, u64 texture, s32 snap, f32 x, f32 y, f32 width, f32 height) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 end0;
    s32 end1;
    s32 buffer;
    u64 first;
    s32 u0;
    s32 u1;
    f32 scale = 16.0f;

    end0 = u + u_width;
    end1 = v + v_height;
    u0 = u << 4;
    u1 = end0 << 4;
    width = (x + width) * scale;
    height = (y + height) * scale;
    x *= scale;
    y *= scale;
    x0 = (s32)width + screen_info[4] - 8;
    x1 = (s32)x + screen_info[4] - 8;
    y0 = (s32)y + screen_info[5] - 8;
    y1 = (s32)height + screen_info[5] - 8;
    if (x1 > 0x9000 || x0 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }
    if (snap != 0) {
        x1 = (x1 & 0xFFF0) + 8;
        x0 = (x0 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
    }
    buffer = display_list_cursor;
    *(u64 *)(buffer + 0x00) = texture;
    *(u64 *)(buffer + 0x08) = 0x154;
    first = ((u64)(end0 - 1) << 14) | 0xA;
    *(u64 *)(buffer + 0x10) = ((u64)u << 4) | first |
                              ((u64)v << 24) | ((u64)(end1 - 1) << 34);
    *(u64 *)(buffer + 0x18) = colors[0];
    *(u64 *)(buffer + 0x20) = (v << 20) + u0;
    *(u64 *)(buffer + 0x28) = (u64)x1 | ((u64)y0 << 16);
    *(u64 *)(buffer + 0x30) = colors[1];
    *(u64 *)(buffer + 0x38) = (v << 20) + u1;
    *(u64 *)(buffer + 0x40) = (u64)x0 | ((u64)y0 << 16);
    *(u64 *)(buffer + 0x48) = colors[2];
    *(u64 *)(buffer + 0x50) = (end1 << 20) + u0;
    *(u64 *)(buffer + 0x58) = (u64)x1 | ((u64)y1 << 16);
    *(u64 *)(buffer + 0x60) = colors[3];
    *(u64 *)(buffer + 0x68) = (end1 << 20) + u1;
    *(u64 *)(buffer + 0x70) = (u64)x0 | ((u64)y1 << 16);
    *(u64 *)(buffer + 0x78) = 0;
    display_list_cursor += 0x80;
    gs_state_cache_update((s32)&D_00221270, 6, texture);
    return 1;
}
