/* cflags: */
/* C from the PAL source src/pal/game/render/draw_sprite_shadowed.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
extern s32 display_list_cursor;
extern s32 D_00221270;
extern s32 gs_state_cache_update(s32, u32, s64);

/* Queues a clamped sprite twice: first in the shadow color shifted by the offset, then in the
   main color in place. Returns 0 when it is off screen. */
s32 draw_sprite_shadowed(s32 u, s32 v, s32 u_width, s32 v_height, u64 color, u64 shadow_color, u64 texture, s32 snap, f32 x, f32 y, f32 width, f32 height, f32 shadow_x, f32 shadow_y) {
    s32 x1;
    s32 x0;
    s32 y0;
    s32 y1;
    s32 u0;
    s32 u1;
    s32 v0;
    s32 v1;
    s32 du;
    s32 dv;
    s32 end0;
    s32 end1;
    s32 buffer;
    u64 first;
    u64 head;
    u64 st0;
    u64 st1;
    u64 q28;
    u64 q38;
    f32 scale = 16.0f;

    width = (x + width) * scale;
    height = (y + height) * scale;
    x *= scale;
    y *= scale;
    shadow_x *= scale;
    shadow_y *= scale;
    du = (s32)shadow_x;
    dv = (s32)shadow_y;
    x1 = (s32)x + screen_info[4] - 8;
    x0 = (s32)width + screen_info[4] - 8;
    y0 = (s32)y + screen_info[5] - 8;
    y1 = (s32)height + screen_info[5] - 8;
    u1 = x1 + du;
    v0 = y0 + dv;
    u0 = x0 + du;
    v1 = y1 + dv;
    if (x1 > 0x9000 || x0 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }
    if (snap != 0) {
        x1 = (x1 & 0xFFF0) + 8;
        x0 = (x0 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
        u1 = (u1 & 0xFFF0) + 8;
        u0 = (u0 & 0xFFF0) + 8;
        v0 = (v0 & 0xFFF0) + 8;
        v1 = (v1 & 0xFFF0) + 8;
    }
    end0 = u + u_width;
    end1 = v + v_height;
    first = ((u64)(end0 - 1) << 14) | 0xA;
    head = ((u64)u << 4) | first | ((u64)v << 24) | ((u64)(end1 - 1) << 34);
    st0 = (v << 20) | (u << 4);
    st1 = (end1 << 20) | (end0 << 4);
    q28 = (u64)u1 | ((u64)v0 << 16);
    q38 = (u64)u0 | ((u64)v1 << 16);
    buffer = display_list_cursor;
    *(u64 *)(buffer + 0x00) = texture;
    *(u64 *)(buffer + 0x08) = 0x156;
    *(u64 *)(buffer + 0x10) = head;
    *(u64 *)(buffer + 0x18) = shadow_color;
    *(u64 *)(buffer + 0x20) = st0;
    *(u64 *)(buffer + 0x38) = q38;
    *(u64 *)(buffer + 0x30) = st1;
    *(u64 *)(buffer + 0x28) = q28;
    *(u64 *)(buffer + 0x40) = texture;
    *(u64 *)(buffer + 0x48) = 0x156;
    *(u64 *)(buffer + 0x50) = head;
    *(u64 *)(buffer + 0x58) = color;
    *(u64 *)(buffer + 0x60) = st0;
    *(u64 *)(buffer + 0x68) = (u64)x1 | ((u64)y0 << 16);
    *(u64 *)(buffer + 0x70) = st1;
    *(u64 *)(buffer + 0x78) = (u64)x0 | ((u64)y1 << 16);
    display_list_cursor += 0x80;
    gs_state_cache_update((s32)&D_00221270, 6, texture);
    return 1;
}
