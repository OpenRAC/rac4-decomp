#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u32 *display_list_cursor;
extern u8 frame_composite_alternate_setup_packet[], frame_composite_default_setup_packet[], frame_composite_packet[], D_003D9F40[];
/* Appends three prebuilt packets to the display list: a two-quadword one chosen by the argument,
   the frame blit and a three-quadword one. */
void gfx_queue_frame_composite(s32 alternate)
{
    display_list_cursor[0] = 0x30000002;
    if (alternate)
        display_list_cursor[1] = (u32)frame_composite_alternate_setup_packet;
    else
        display_list_cursor[1] = (u32)frame_composite_default_setup_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000029;
    display_list_cursor[1] = (u32)frame_composite_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000029;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)D_003D9F40;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    display_list_cursor += 4;
}
