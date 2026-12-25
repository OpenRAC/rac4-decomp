#include "common.h"
#include "names/pal/game_data.h"

/* Reference: OpenRAC/OpenRAC@73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde
 * OpenRAC/games/rac3/ntsc/src/frontbin/3896E8.c func_0038DF10.
 * Independently reconstructed from RAC4 PAL retail. */

extern u32 *display_list_cursor;
extern u8 D_003D9FF0[], D_003DA010[], D_0020BF90[], D_003D9F80[];
/* Appends three prebuilt packets to the display list: a two-quadword one chosen by the argument,
   the frame blit and a three-quadword one. */
void func_00459FD0(s32 alternate)
{
    display_list_cursor[0] = 0x30000002;
    if (alternate)
        display_list_cursor[1] = (u32)D_003D9FF0;
    else
        display_list_cursor[1] = (u32)D_003DA010;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000029;
    display_list_cursor[1] = (u32)D_0020BF90;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000029;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)D_003D9F80;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    display_list_cursor += 4;
}
