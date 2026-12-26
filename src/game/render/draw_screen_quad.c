/* cflags: */
/* C from the PAL source src/pal/game/render/draw_screen_quad.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef int Quad __attribute__((mode(TI)));
extern u8 *display_list_cursor;
extern s32 screen_info[];
extern Quad screen_quad_textured_gif_tag;
extern Quad screen_quad_flat_gif_tag;
u32 screen_draw_depth = 0;

/* Queues a screen quad from four x, y pairs and four colors at the current screen depth. A
   nonzero TEX0 value textures it with the whole texture. */
void draw_screen_quad(f32 *corners, u32 *colors, u64 tex0)
{
    s32 n;
    s32 tw;
    s32 th;
    s32 u_size;
    s32 v_size;
    Quad *tag;
    u8 *p;

    if (tex0 != 0) {
        u_size = (tex0 >> 26) & 0xF;
        v_size = (tex0 >> 30) & 0xF;
        n = 8;
        u_size = 1 << u_size;
        v_size = 1 << v_size;
        v_size <<= 20;
        u_size <<= 4;
    } else {
        n = 6;
    }
    *(u32 *)(display_list_cursor + 0) = n | 0x10000000;
    *(u32 *)(display_list_cursor + 4) = 0;
    *(u32 *)(display_list_cursor + 8) = 0;
    *(u32 *)(display_list_cursor + 12) = n | 0x50000000;
    display_list_cursor += 16;
    if (n == 8) {
        tag = &screen_quad_textured_gif_tag;
    } else {
        tag = &screen_quad_flat_gif_tag;
    }
    *(Quad *)display_list_cursor = *tag;
    p = display_list_cursor;
    display_list_cursor = p + 16;
    if (n == 8) {
        *(u64 *)(p + 0x10) = tex0;
        *(u64 *)(p + 0x18) = 0x15C;
        *(u64 *)(p + 0x20) = colors[0];
        *(u64 *)(p + 0x28) = 0;
        *(u64 *)(p + 0x30) = (u64)(((s32)corners[0] << 4) + screen_info[4] - 8)
                           | ((u64)(((s32)corners[1] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        *(u64 *)(p + 0x38) = colors[1];
        *(u64 *)(p + 0x40) = u_size;
        *(u64 *)(p + 0x48) = (u64)(((s32)corners[2] << 4) + screen_info[4] - 8)
                           | ((u64)(((s32)corners[3] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        *(u64 *)(p + 0x50) = colors[2];
        *(u64 *)(p + 0x58) = v_size;
        *(u64 *)(p + 0x60) = (u64)(((s32)corners[4] << 4) + screen_info[4] - 8)
                           | ((u64)(((s32)corners[5] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        *(u64 *)(p + 0x68) = colors[3];
        *(u64 *)(p + 0x70) = v_size + u_size;
        *(u64 *)(p + 0x78) = (u64)(((s32)corners[6] << 4) + screen_info[4] - 8)
                           | ((u64)(((s32)corners[7] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        display_list_cursor += 0x70;
        return;
    }
    *(u64 *)(p + 0x10) = 0x4C;
    *(u64 *)(p + 0x18) = colors[0];
    *(u64 *)(p + 0x20) = (u64)(((s32)corners[0] << 4) + screen_info[4] - 8)
                       | ((u64)(((s32)corners[1] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
    *(u64 *)(p + 0x28) = colors[1];
    *(u64 *)(p + 0x30) = (u64)(((s32)corners[2] << 4) + screen_info[4] - 8)
                       | ((u64)(((s32)corners[3] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
    *(u64 *)(p + 0x38) = colors[2];
    *(u64 *)(p + 0x40) = (u64)(((s32)corners[4] << 4) + screen_info[4] - 8)
                       | ((u64)(((s32)corners[5] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
    *(u64 *)(p + 0x48) = colors[3];
    *(u64 *)(p + 0x50) = (u64)(((s32)corners[6] << 4) + screen_info[4] - 8)
                       | ((u64)(((s32)corners[7] << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
    *(u64 *)(p + 0x58) = 0;
    display_list_cursor += 0x50;
}
