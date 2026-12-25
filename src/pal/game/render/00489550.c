#include "common.h"
#include "names/pal/game_data.h"

/* Reference: OpenRAC/OpenRAC@73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde
 * OpenRAC/games/rac3/ntsc/src/frontbin/39BC00.c func_0039C028.
 * Independently reconstructed from RAC4 PAL retail. */

typedef struct {
    u8 prefix[0x74];
    s32 count;
} State;
extern State level_load_state;
extern u32 *display_list_cursor;
extern u32 D_0021DAFC;
extern u8 D_0020C220[];
extern s32 D_0023A900[];
extern void func_00449D20(void), func_00449E80(void);
/* Builds a DMA chain at `packet`: two referenced data blocks, then what one of two drawing
   routines adds, then an end tag; the chain cursor is left after it. */
void func_00489550(u32 *buffer)
{
    display_list_cursor = buffer;
    buffer[0] = 0x30000009;
    display_list_cursor[1] = (D_0021DAFC + 0xC0) & 0x0FFFFFFF;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor[4] = 0x30000025;
    display_list_cursor[5] = (u32)D_0020C220;
    display_list_cursor[6] = 0;
    display_list_cursor[7] = 0x50000025;
    display_list_cursor += 8;
    level_load_state.count++;
    if (D_0023A900[0] != 0) {
        func_00449D20();
        buffer = display_list_cursor;
    } else {
        func_00449E80();
        buffer = display_list_cursor;
    }
    buffer[0] = 0x70000000;
    display_list_cursor[1] = 0;
    display_list_cursor += 4;
}
