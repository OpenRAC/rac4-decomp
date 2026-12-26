/* cflags: @stackargs -mno-split-addresses */
#include "common.h"
#include "stack_args.h"
#include "pal/command_buffer.h"
#include "names/game.h"
#include "names/resident_data.h"

extern char vu1_rect_program_entry[];

void vif_add_flat_rect_strips(PalCommandCursor *p, int *count, int a, int b, int c, int d, int e);

void vif_draw_color_rect(PalCommandCursor *p, s32 *n, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13) STACK_ARGS;

/* Appends a vector unit 1 packet that gives a target (buffer, width, height) and a color, then
   the strips of a rectangle from (x0, y0) to (x1, y1). */
/* Appends the packet that selects a sub-rectangle of the frame as a texture (four register pairs and a
 * tag that calls the shared block), then the vertices of its quad through `vif_add_flat_rect_strips`. */
void vif_draw_color_rect(PalCommandCursor *cursor, s32 *packet_count, s32 target, s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0,
                   s32 x1, s32 y1, s32 red, s32 green, s32 blue, s32 alpha) {
    u64 **pairs = &cursor->pairs;
    *(*pairs)++ = (u64)(*packet_count | 0x64048000) << 32;
    *(*pairs)++ = 0x1183400000008003ULL;
    *(*pairs)++ = ((s64)(target_width - 1) << 16) | ((s64)(target_height - 1) << 48);
    *(*pairs)++ = (target >> 13) | ((s64)target_pages << 16);
    *(*pairs)++ = red | ((s64)green << 8) | ((s64)blue << 16) | ((s64)alpha << 24);
    *(*pairs)++ = (u32)(*packet_count | 0x72048000) | 0x14D410E00000000ULL;
    *(*pairs)++ = (u32)(((s32)vu1_rect_program_entry >> 3) | 0x14000000);
    *(*pairs)++ = 0;
    *packet_count += 4;
    vif_add_flat_rect_strips(cursor, packet_count, x0, y0, x1, y1, 0);
}
