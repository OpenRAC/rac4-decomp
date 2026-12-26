/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void moby_call_switch_callback(unsigned char *object, s32 arg1);
extern void moby_group_for_each(s32, s32);
extern u8 *moby_array_short;

// Releases the two groups of object ids held by the object's data block.
void trigger_relay_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 *q;
    s32 i = 1;

    *(s32 *)(pvars + 0x48) = 0;
    q = (s32 *)(pvars + 0x30);
    do {
        if (*q != -1) {
            moby_call_switch_callback((u8 *)(*q << 8) + (s32)moby_array_short, 0);
        }
        q++;
        i--;
    } while (i >= 0);
    q = (s32 *)(pvars + 0x38);
    i = 1;
    do {
        s32 v = *q;
        q++;
        moby_group_for_each(v, 0);
        i--;
    } while (i >= 0);
}
