#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 level_packet_buffer_sizes[];
extern s32 packet_buffer_size;
extern s32 D_0021EDEC;
extern s32 D_0021EDE8;
extern void packet_buffer_update_limits(void);

/* Initialize the mode-dependent addresses and continue setup. */
void packet_buffer_set_level_size(void)
{
    s32 value = 0x160000;
    s32 mode;
    packet_buffer_size = value;
    mode = current_level;
    if (mode > 0) {
        if (mode < 20) {
            packet_buffer_size = level_packet_buffer_sizes[mode];
        } else if (mode < 40) {
            packet_buffer_size = level_packet_buffer_sizes[mode - 20];
        } else if (mode < 60) {
            packet_buffer_size = 0x120000;
        } else if (mode < 80) {
            packet_buffer_size = 0x120000;
        } else {
            packet_buffer_size = value;
        }
    }
    D_0021EDEC = 0xF000;
    D_0021EDE8 = 0x1E000;
    packet_buffer_update_limits();
}
