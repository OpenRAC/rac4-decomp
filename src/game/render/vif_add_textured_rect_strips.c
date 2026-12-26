/* cflags: @stackargs -mno-split-addresses */
#include "common.h"
#include "stack_args.h"
#include "pal/command_buffer.h"
#include "names/game.h"
#include "names/resident_data.h"
extern char rect_strip_vu1_entry[];
extern char vu1_rect_program_entry[];

void vif_add_textured_rect_strips(PalCommandCursor *p, int *count, int a, int b, int c, int d, int e, int f, int g, int h, int i) STACK_ARGS;

/* Writes the packets that run two micro programs on vector unit 1 for one strip, with its parameters in front: its ends, the
 * step of each of its pieces of 512 units and the step of the texture. count is the packet counter. */
void vif_add_textured_rect_strips(PalCommandCursor *cursor, int *packet_count, int x0, int y0, int u0, int v0, int x1, int y1, int u1, int v1, int z) {
    int width = x1 - x0;
    int strips = width >> 9;
    *cursor->words++ = *packet_count | 0x6c038000;
    *cursor->words++ = 0x8002;
    *cursor->words++ = v1 | 0x20000000;
    *cursor->words++ = 0x53;
    *cursor->words++ = strips;
    *cursor->words++ = u0;
    *cursor->words++ = v0;
    *cursor->words++ = y1;
    *cursor->words++ = (u1 - u0) / strips;
    *cursor->words++ = x0;
    *cursor->words++ = y0;
    *cursor->words++ = z;
    *cursor->words++ = width / strips;
    *cursor->words++ = ((int)rect_strip_vu1_entry >> 3) | 0x14000000;
    *packet_count += 10;
    *cursor->words++ = *packet_count | 0x64018000;
    *cursor->words++ = 0x8001;
    *cursor->words++ = 0x10000000;
    *cursor->words++ = *packet_count | 0x72028000;
    *cursor->words++ = 0x3f0e;
    *cursor->words++ = ((int)vu1_rect_program_entry >> 3) | 0x14000000;
    *packet_count += 2;
}
