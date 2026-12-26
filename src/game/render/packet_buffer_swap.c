#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_0021EDE8;
extern s32 D_0021EDEC;
extern s32 D_00221310;
extern s32 packet_buffer_write_limit_short;
extern s32 packet_buffer_moby_end_short;
extern s32 packet_buffers_short[];
extern s32 display_list_cursor_short;
extern s32 packet_buffer_size_short;
extern s32 packet_buffer_index_short;

// Like `packet_buffer_update_limits` but first switch to the other buffer (index 1 - `packet_buffer_index_short`)
// and record the chosen buffer in `display_list_cursor_short`.
void packet_buffer_swap(void) {
    s32 index;
    s32 selected;
    s32 value;
    s32 diff;

    index = 1 - packet_buffer_index_short;
    selected = packet_buffers_short[index];
    value = (selected + packet_buffer_size_short) & 0xFFFFE000;
    packet_buffer_index_short = index;
    diff = value - D_0021EDE8;
    display_list_cursor_short = selected;
    packet_buffer_write_limit_short = value - D_0021EDEC;
    packet_buffer_moby_end_short = diff - 0x2000;
    D_00221310 = diff;
}
