/* C adapted from rac3-decomp func_003A9748 (NTSC-U func_003A9600, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 *display_list_cursor;
extern void func_004537D0(u32 *, s32, s32);
/* Appends a VIF unpack of count qwords to the VU address, copying the data inline into the DMA
   list. */
void vif_add_unpack_data(u32 vu_address, s32 source, u32 qword_count) {
    display_list_cursor[0] = qword_count | 0x10000000;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0x1000404;
    display_list_cursor[3] = vu_address | (qword_count << 16) | 0x6C000000;
    display_list_cursor += 4;
    func_004537D0(display_list_cursor, source, qword_count << 4);
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + (qword_count << 4));
}

