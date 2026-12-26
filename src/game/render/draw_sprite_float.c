/* cflags: */
/* C from the PAL source src/pal/game/render/draw_sprite_float.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 screen_info[];
extern s32 display_list_cursor;
extern u128 sprite_packet_tag;
extern s32 D_00221270;
extern s32 gs_state_cache_update(s32, u32, s64);

/* Queues a textured screen rectangle at float pixel coordinates, showing the texel rectangle u,
   v with the given color and texture. */
void draw_sprite_float(s32 u, s32 v, s32 u_width, s32 v_height, u64 color, u64 texture, f32 x, f32 y, f32 width, f32 height) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 u1;
    s32 v1;
    u64 *q;
    u64 z;
    f32 scale = 16.0f;
    s32 yo;
    s32 xo;

    xo = screen_info[4];
    yo = screen_info[5];
    *(u32 *)(display_list_cursor + 0) = 0x10000007;
    u1 = (u + u_width) << 4;
    *(u32 *)(display_list_cursor + 4) = 0;
    *(u32 *)(display_list_cursor + 8) = 0;
    *(u32 *)(display_list_cursor + 12) = 0x50000007;
    y0 = (s32)(y * scale) + yo - 8;
    y1 = (s32)((y + height) * scale) + yo - 8;
    x0 = (s32)(x * scale) + xo - 8;
    x1 = (s32)((x + width) * scale) + xo - 8;
    display_list_cursor += 0x10;
    *(u128 *)display_list_cursor = sprite_packet_tag;
    display_list_cursor += 0x10;
    q = (u64 *)display_list_cursor;
    v1 = (v + v_height) << 20;
    z = 0xFFFFF000ULL << 24;
    q[0] = texture;
    q[1] = 0x154;
    q[2] = color;
    q[3] = (v << 20) + (u << 4);
    q[4] = (u64)x0 | ((u64)y0 << 16) | z;
    q[5] = (v << 20) + u1;
    q[6] = (u64)x1 | ((u64)y0 << 16) | z;
    q[7] = v1 + (u << 4);
    q[8] = (u64)x0 | ((u64)y1 << 16) | z;
    q[9] = v1 + u1;
    q[10] = (u64)x1 | ((u64)y1 << 16) | z;
    q[11] = 0;
    display_list_cursor += 0x60;
    gs_state_cache_update((s32)&D_00221270, 6, texture);
}
