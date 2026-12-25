#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 screen_info[];
extern s32 display_list_cursor;
extern s32 D_00221370;
extern s32 gs_state_cache_update(s32, u32, s64);

/* Queues a textured sprite whose sampling is clamped to its texel rectangle. Returns 0 without
   drawing when it is off screen; a nonzero snap flag aligns the corners to pixel centers. */
s32 draw_sprite_clamped(s32 u, s32 v, s32 u_width, s32 v_height, u64 color, u64 texture, s32 snap, f32 x, f32 y, f32 width, f32 height) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 end1;
    s32 buffer;
    u64 first;
    u64 packet0;
    u64 packet1;
    u64 packet2;
    u64 packet3;
    u64 packet4;
    f32 scale = 16.0f;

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
    end1 = v + v_height;
    first = ((u64)(u + u_width - 1) << 14) | 0xA;
    packet0 = ((u64)u << 4) | first |
              ((u64)v << 24) | ((u64)(end1 - 1) << 34);
    packet2 = (u64)(v << 20) | (u64)(u << 4);
    packet3 = (u64)x1 | ((u64)y0 << 16);
    packet4 = (u64)(end1 << 20) | (u64)((u + u_width) << 4);
    packet1 = (u64)x0 | ((u64)y1 << 16);
    buffer = display_list_cursor;
    *(u64 *)(buffer + 0x38) = packet1;
    *(u64 *)(buffer + 0x10) = packet0;
    *(u64 *)(buffer + 8) = 0x156;
    *(u64 *)(buffer + 0x18) = (u64)color;
    *(u64 *)(buffer + 0x20) = packet2;
    *(u64 *)(buffer + 0x28) = packet3;
    *(u64 *)(buffer + 0x30) = packet4;
    *(u64 *)buffer = (u64)texture;
    display_list_cursor += 0x40;
    gs_state_cache_update((s32)&D_00221370, 6, texture);
    return 1;
}
