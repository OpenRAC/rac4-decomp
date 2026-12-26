/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 video_setup_screen(s32);
s32 video_reset_mode();
s32 packet_wait_flags(s32);
extern s32 progressive_scan_view[];
#define D_0021DE6C (D_0021DE6C_[0])

/* Stores the display mode, calls `packet_wait_flags`(1) and reapplies the display setup. */
void display_mode_set(s32 mode) {
    progressive_scan = mode;
    packet_wait_flags(1);
    video_reset_mode();
    video_setup_screen(0);
}
