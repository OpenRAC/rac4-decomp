/* cflags: -fno-rerun-loop-opt */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 screen_width;
    s32 screen_height;
    u8 pad20[8];
    s32 buffer_width;
    u8 pad2C[8];
    s32 region_left;
    s32 region_top;
    s32 region_right;
    s32 region_bottom;
} ScreenEffectsConfig;

extern s32 vram_layout[];
extern ScreenEffectsConfig screen_effects_config;
extern u32 *display_list_cursor;

/* Appends a screen-wide effect pass to the packet list: sets its registers, then draws one sprite for every 16 pixels of
 * the screen's width. Each sprite reads the left 8 pixels of its 16 and writes them 8 pixels to the right. */
void screen_strip_shift_pass(void)
{
    u64 *start = (u64 *)(display_list_cursor + 4);
    u64 *p = start;
    s32 x;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 count;
    long step;
    s32 i;
    u32 qwc;

    *p++ = 0x1000000000000008UL;
    *p++ = 0xE;
    *p++ = (vram_layout[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *p++ = 0x4D;
    *p++ = (vram_layout[2] >> 13) | 0x31000000 | 0x100000000UL;
    *p++ = 0x4F;
    *p++ = 0x30000;
    *p++ = 0x48;
    *p++ = 0;
    *p++ = 0x19;
    *p++ = ((u64)(screen_effects_config.screen_width - 1) << 16) | ((u64)(screen_effects_config.screen_height * 2 - 1) << 48);
    *p++ = 0x41;
    *p++ = 0;
    *p++ = 0x3F;
    *p++ = 0;
    *p++ = 0x15;
    *p++ = ((s64)vram_layout[2] >> 8) | ((s64)screen_effects_config.buffer_width << 14) | 0xEAB200000UL;
    *p++ = 7;
    *p++ = 0x2400000000000001UL;
    *p++ = 1;
    *p++ = 0x3F80000080808080UL;
    *p++ = 0x316;
    x = screen_effects_config.region_left & -0x40;
    x1 = (screen_effects_config.region_right + 0x3F) & -0x40;
    count = (x1 - x) >> 4;
    y0 = (screen_effects_config.region_top * 2) & -0x40;
    y1 = (screen_effects_config.region_bottom * 2 + 0x3F) & -0x40;
    *p++ = count | 0x8000 | 0x4400000000000000UL;
    *p++ = 0x5353;
    step = 0x10;
    for (i = 0; i < count; i++) {
        *p++ = ((x << 4) + 8) | ((s64)((y0 << 4) + 8) << 16);
        *p++ = ((x << 4) + 0x80) | ((s64)(y0 << 4) << 16);
        *p++ = (((x + 8) << 4) + 8) | ((s64)((y1 << 4) + 8) << 16);
        *p++ = ((x + 16) << 4) | ((s64)(y1 << 4) << 16);
        x += step;
    }
    qwc = (u32)((u8 *)p - (u8 *)start) >> 4;
    display_list_cursor[0] = qwc | 0x10000000;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = qwc | 0x50000000;
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + ((qwc << 4) + 0x10));
}
