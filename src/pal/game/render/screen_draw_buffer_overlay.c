/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    s32 width, height;
    u8 pad34[0x10];
    f32 scaleX, scaleY;
} Type1;

extern Type1 screen_effects_config[];
extern s32 screen_info[];
extern u8 *display_list_cursor;
extern void gif_add_textured_rect_strips(PalCommandCursor *, s32, s32, s32, s32, s32, s32, s32, s32, u32);

/* Emit a textured display packet and advance the DMA write cursor. */
void screen_draw_buffer_overlay(s32 texture, s32 width, s32 height, s32 blend, s32 mode, s32 frame, u32 color, u32 flags)
{
    s32 logWidth, logHeight;
    s32 source, destination;
    u64 blendWord;
    s32 x, y, right, bottom;
    u32 count;
    u64 *start;
    PalCommandCursor cursor;

    if (width < 64)
        width = 64;
    if (height < 64)
        height = 64;
    if (width & (width - 1))
        logWidth = 31 - plzcw_asm(width);
    else
        logWidth = 30 - plzcw_asm(width);
    if (height & (height - 1))
        logHeight = 31 - plzcw_asm(height);
    else
        logHeight = 30 - plzcw_asm(height);

    start = (u64 *)(display_list_cursor + 16);
    cursor.pairs = start;
    *cursor.pairs = 0x1000000000000004ULL;
    *++cursor.pairs = 0xE;
    source = blend ? 2 : 1;
    destination = mode ? 1 : 2;
    blendWord = ((u64)source << 2) | ((u64)destination << 4) | 0x40;
    *++cursor.pairs = blendWord | ((u64)frame << 32);
    *++cursor.pairs = 0x42;
    *++cursor.pairs = 5;
    *++cursor.pairs = 8;
    *++cursor.pairs = (u64)(texture >> 8) | ((u64)(width >> 6) << 14) |
        ((u64)logWidth << 26) | ((u64)logHeight << 30) | (1ULL << 34);
    *++cursor.pairs = 6;
    *++cursor.pairs = 0x53001;
    *++cursor.pairs = 0x47;
    *++cursor.pairs = 0x2400000000000001ULL;
    *++cursor.pairs = 1;
    *++cursor.pairs = (s64)(s32)(color | 0x80000000u);
    *++cursor.pairs = 0x156;

    ++cursor.pairs;
    x = screen_info[4];
    y = screen_info[5];
    right = (screen_effects_config->width << 4) + x;
    bottom = (screen_effects_config->height << 4) + y;
    width = (s32)(width * screen_effects_config->scaleX);
    height = (s32)(height * screen_effects_config->scaleY);
    gif_add_textured_rect_strips(&cursor, x - 8, y - 8, 8, 8, right - 8, bottom - 8,
                  (width << 4) | 8, (height << 4) + 8, flags);

    *cursor.pairs++ = 0x1000000000008001ULL;
    *cursor.pairs++ = 0xE;
    *cursor.pairs++ = 0;
    *cursor.pairs++ = 0x3F;
    *cursor.pairs++ = 0x1400000000000001ULL;
    *cursor.pairs++ = 0xE;
    *cursor.pairs++ = 0x60;
    *cursor.pairs++ = 0x14;

    count = ((u32)((u8 *)cursor.pairs - (u8 *)start)) >> 4;
    ((u32 *)display_list_cursor)[0] = 0x10000000 | count;
    ((u32 *)display_list_cursor)[1] = 0;
    ((u32 *)display_list_cursor)[2] = 0;
    ((u32 *)display_list_cursor)[3] = 0x50000000 | count;
    display_list_cursor += (count << 4) + 16;
}
