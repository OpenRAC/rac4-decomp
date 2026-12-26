/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern char vu1_rect_program_entry[];

extern void vif_add_textured_rect_strips(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Raises width and height to at least 64, takes their log2 with plzcw, emits two GIF packets and calls `vif_add_textured_rect_strips` after each. */
void vif_copy_buffer(PalCommandCursor *p, s32 *n, s32 tbp, s32 width, s32 height, s32 fbp)
{
    u64 **q = &p->pairs;
    s32 log_w;
    s32 log_h;

    if (width < 64) {
        width = 64;
    }
    if (height < 64) {
        height = 64;
    }

    if (width & (width - 1)) {
        log_w = 31 - plzcw_asm(width);
    } else {
        log_w = 30 - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log_h = 31 - plzcw_asm(height);
    } else {
        log_h = 30 - plzcw_asm(height);
    }
    *(*q)++ = (u64)(*n | 0x64078000) << 32;
    *(*q)++ = 0x118B400000008006ULL;
    *(*q)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*q)++ = (u64)(tbp >> 8) | ((u64)(width >> 6) << 14) | ((u64)log_w << 26) | ((u64)log_h << 30) | ((u64)1 << 34);
    *(*q)++ = (u64)(fbp >> 13) | ((u64)(width >> 6) << 16);
    *(*q)++ = 0x60;
    *(*q)++ = 5;
    *(*q)++ = 0x80808080;
    *(*q)++ = (u32)(*n | 0x72078000) | 0x4D07410E00000000ULL;
    *(*q)++ = ((u64)(u32)(((s32)vu1_rect_program_entry >> 3) | 0x14000000) << 32) | 0x10915;
    *n += 7;
    vif_add_textured_rect_strips(p, n, 0xA0, 0xA0, 0, 0, (width << 4) + 0xA0, (height << 4) + 0xA0, width << 4, height << 4, 0);
    *(*q)++ = (u64)(*n | 0x64038000) << 32;
    *(*q)++ = 0x1000000000008002ULL;
    *(*q)++ = (u64)(fbp >> 8) | ((u64)(width >> 6) << 14) | ((u64)log_w << 26) | ((u64)log_h << 30) | ((u64)1 << 34);
    *(*q)++ = (u64)(tbp >> 13) | ((u64)(width >> 6) << 16);
    *(*q)++ = (u32)(*n | 0x72038000) | 0x4D070E00000000ULL;
    *(*q)++ = (u32)(((s32)vu1_rect_program_entry >> 3) | 0x14000000);
    *n += 3;
    vif_add_textured_rect_strips(p, n, 0xA0, 0xA0, 0x10, 0x10, (width << 4) + 0xA0, (height << 4) + 0xA0, (width + 1) << 4,
                  (height + 1) << 4, 0);
}
