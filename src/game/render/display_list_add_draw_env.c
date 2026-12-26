/* C adapted from rac3-decomp func_003A9AF8 (NTSC-U func_003A99B0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern u32 *display_list_cursor;
extern u8 frame_env_gif_packet[];
extern u8 scissor_gif_packet[];
extern void copy_aligned();
/* Appends the drawing environment setup to the DMA list: a reference to a 9 qword block and an
   inline copy of 3 more qwords. */
void display_list_add_draw_env(void) {
    display_list_cursor[0] = 0x30000009;
    display_list_cursor[1] = (u32)frame_env_gif_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x10000003;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    display_list_cursor += 4;
    copy_aligned(display_list_cursor, scissor_gif_packet, 0x30);
    display_list_cursor = (u32 *)((u8 *)display_list_cursor + 0x30);
}

