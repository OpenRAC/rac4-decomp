/* cflags: -mno-split-addresses */
#include "pal/command_buffer.h"
#include "names/game.h"
#include "names/resident_data.h"
extern char rect_strip_vu1_entry[];
extern char vu1_rect_program_entry[];


/* Appends the packets that run two micro programs on vector unit 1 for one untextured rectangle,
   sent as vertical pieces 512 units wide. count is the packet counter. */
void vif_add_flat_rect_strips(PalCommandCursor *cursor, int *packet_count, int x0, int y0, int x1, int y1, int z) {
    int width = x1 - x0;
    int strips = width >> 9;
    *cursor->words++ = *packet_count | 0x6c038000;
    *cursor->words++ = 0x8002;
    *cursor->words++ = 0x20000000;
    *cursor->words++ = 0x5f;
    *cursor->words++ = strips;
    cursor->words[2] = y1;
    cursor->words += 4;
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
