#include "common.h"
#include "names/levels.h"

// Count how many of the four slots at +0x50 of the linked +0xAC object are set
// (not -1) while their flag byte at +0x8C is zero.
s32 message_trigger_count_unused(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *used = pvars + 0x8C;
    s32 *slots = (s32 *)(pvars + 0x50);
    s32 i;
    s32 count = 0;
    for (i = 0; i < 4; i++) {
        if (slots[i] != -1 && used[i] == 0) count++;
    }
    return count;
}
