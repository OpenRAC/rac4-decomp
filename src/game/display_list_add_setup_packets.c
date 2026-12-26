#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 display_list_cursor_short;
extern s32 D_003DBFA0[];
extern s32 frame_composite_packet_short[];
extern s32 D_003D9F40[];
// Writes three 16-byte packet entries at `display_list_cursor_short` and advances it.
void display_list_add_setup_packets(void) {
    s32 t;
    ((s32 *)display_list_cursor_short)[0] = 0x30000002;
    ((s32 *)display_list_cursor_short)[1] = (s32)D_003DBFA0;
    ((s32 *)display_list_cursor_short)[2] = 0;
    ((s32 *)display_list_cursor_short)[3] = 0x50000002;
    t = display_list_cursor_short;
    display_list_cursor_short = t + 0x10;
    ((s32 *)t)[4] = 0x30000029;
    ((s32 *)display_list_cursor_short)[1] = (s32)frame_composite_packet_short;
    ((s32 *)display_list_cursor_short)[2] = 0;
    ((s32 *)display_list_cursor_short)[3] = 0x50000029;
    t = display_list_cursor_short;
    display_list_cursor_short = t + 0x10;
    ((s32 *)t)[4] = 0x30000003;
    ((s32 *)display_list_cursor_short)[1] = (s32)D_003D9F40;
    ((s32 *)display_list_cursor_short)[2] = 0;
    ((s32 *)display_list_cursor_short)[3] = 0x50000003;
    display_list_cursor_short = display_list_cursor_short + 0x10;
}
