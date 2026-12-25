#include "common.h"
#include "names/game_data.h"

extern u32 *display_list_cursor;
extern u8 D_003D9FB0[], D_003D9FD0[], D_0020BF10[], D_003D9F40[];
/* Appends three prebuilt packets to the display list: a two-quadword one chosen by the argument,
   the frame blit and a three-quadword one. */
void func_004597B8(s32 alternate)
{
    display_list_cursor[0] = 0x30000002;
    if (alternate)
        display_list_cursor[1] = (u32)D_003D9FB0;
    else
        display_list_cursor[1] = (u32)D_003D9FD0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000029;
    display_list_cursor[1] = (u32)D_0020BF10;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000029;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)D_003D9F40;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    display_list_cursor += 4;
}
