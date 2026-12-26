#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_0021EDE8;
extern s32 D_0021EDEC;
extern s32 packet_buffer_write_limit_short;
extern s32 packet_buffer_moby_end_short;
extern s32 packet_buffers_short[];
extern s32 packet_buffer_size_short;
extern s32 packet_buffer_index_short;
extern s32 D_00221310;

// Recompute the offsets D_00221310, `packet_buffer_write_limit_short` and `packet_buffer_moby_end_short` from the current
// buffer `packet_buffers_short`[`packet_buffer_index_short`] plus `packet_buffer_size_short`, aligned down to 0x2000, relative to
// D_0021EDE8 and D_0021EDEC.
void packet_buffer_update_limits(void) {
    s32 value;
    s32 diff;

    value = (packet_buffers_short[packet_buffer_index_short] + packet_buffer_size_short) & 0xFFFFE000;
    diff = value - D_0021EDE8;
    packet_buffer_write_limit_short = value - D_0021EDEC;
    packet_buffer_moby_end_short = diff - 0x2000;
    D_00221310 = diff;
}
