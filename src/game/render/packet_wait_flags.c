#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void spin_wait(s32);
s32 packet_pending_flags = 0;

// Wait until none of the bits of mask is set in `packet_pending_flags`, calling
// `spin_wait` (0x400) on each pass.
void packet_wait_flags(s32 mask) {
    while (packet_pending_flags & mask) {
        spin_wait(0x400);
    }
}
