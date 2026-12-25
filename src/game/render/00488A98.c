#include "common.h"
#include "names/game_data.h"

void func_004496E0(void);
void func_00449840(void);
extern s32 *display_list_cursor;
extern s32 D_0021DA7C;
extern s32 D_0020C1A0[];
extern s32 level_load_state[];
extern s32 D_0023A800[];

/* Builds a DMA chain at `packet`: two referenced data blocks, then what one of two drawing
   routines adds, then an end tag; the chain cursor is left after it. */
void func_00488A98(s32 *packet)
{
    display_list_cursor = packet;
    packet[0] = 0x30000009;
    display_list_cursor[1] = (D_0021DA7C + 0xC0) & 0x0FFFFFFF;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor[4] = 0x30000025;
    display_list_cursor[5] = (s32)D_0020C1A0;
    display_list_cursor[6] = 0;
    display_list_cursor[7] = 0x50000025;
    display_list_cursor += 8;
    level_load_state[29]++;
    if (D_0023A800[0] != 0) {
        func_004496E0();
    } else {
        func_00449840();
    }
    display_list_cursor[0] = 0x70000000;
    display_list_cursor[1] = 0;
    display_list_cursor += 4;
}
