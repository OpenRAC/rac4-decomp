#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_switch_is_satisfied(void *);
extern u8 *moby_array_short;
extern s32 moby_group_last_index_short;
extern u16 *moby_group_lists_short[];

/* Check each eligible entry in the indexed list. */
s32 moby_group_switches_are_satisfied(s32 index) {
    s32 byteIndex;
    u16 *p;
    if (index == -1) goto success;
    if (index == 0xFF) return 1;
    byteIndex = index & 0xFF;
    p = moby_group_lists_short[index];
    if (byteIndex == 0xFF || moby_group_last_index_short < index) goto success;
    while (p != 0) {
        u8 *e = moby_array_short + ((*p & 0x7FFF) << 8);
        if (e == 0) goto success;
        if (moby_switch_is_satisfied(e) == 0) return 0;
        p++;
        if (byteIndex == 0xFF) goto success;
        if (moby_group_last_index_short < index) goto success;
        if (p == 0) goto success;
        if ((s16)p[-1] >= 0) continue;
        if (p == moby_group_lists_short[index]) continue;
        break;
    }
success:
    return 1;
}
