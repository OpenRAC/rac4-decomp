/* cflags: -mno-split-addresses */
#include "pal/command_buffer.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 screen_copy_buffer_256;
extern char vu1_rect_program_entry[];

/* Write a command sequence and append its payload. */
void screen_effects_add_buffer_fill(PalCommandCursor *p, s32 *n) {
    u64 **q = &p->pairs;
    *(*q)++ = (u64)(*n | 0x64098000) << 32;
    *(*q)++ = 0x1183400000008009ULL;
    *(*q)++ = 0xA0000000A0ULL;
    *(*q)++ = 0x100000000ULL;
    *(*q)++ = 0x60;
    *(*q)++ = 5;
    *(*q)++ = (screen_copy_buffer_256 >> 13) | 0x40000;
    *(*q)++ = 0xFF000000FF0000ULL;
    *(*q)++ = 0x3040C;
    *(*q)++ = 0;
    *(*q)++ = (u32)(*n | 0x720A8000) | 0x154F190E00000000ULL;
    *(*q)++ = 0x3F0148414D09ULL;
    *(*q)++ = (u32)(((s32)vu1_rect_program_entry >> 3) | 0x14000000);
    *(*q)++ = 0;
    *n += 10;
    vif_add_flat_rect_strips(p, n, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
}
