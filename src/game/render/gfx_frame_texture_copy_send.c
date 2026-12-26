#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Writes a four-word display list entry pair and advances the list pointer. */
extern u8 D_20BCB0[];
extern s32 *display_list_cursor_short;

/* Appends the prebuilt 0x26-quadword frame copy packet to the display list. */
void gfx_frame_texture_copy_send(void) {
    display_list_cursor_short[0] = 0x30000026;
    display_list_cursor_short[1] = (s32) D_20BCB0;
    display_list_cursor_short[2] = 0;
    display_list_cursor_short[3] = 0x50000026;
    display_list_cursor_short += 4;
}
