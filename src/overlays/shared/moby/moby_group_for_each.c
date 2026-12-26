#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_array_short;
extern s32 moby_group_last_index_short;
extern u16 *moby_group_lists_short[];
extern void moby_call_switch_callback(unsigned char *object, s32 arg1);

// Walks the u16 id list of slot group in `moby_group_lists_short`, calling `moby_call_switch_callback` on each referenced object until a stop condition.
void moby_group_for_each(s32 group, s32 arg1) {
    u16 *entry;
    s32 low;
    unsigned char *moby;

    if (group == -1 || group == 0xFF) {
        return;
    }
    low = group & 0xFF;
    entry = moby_group_lists_short[group];
    if (low == 0xFF || moby_group_last_index_short < group || entry == 0) {
        return;
    }
    for (;;) {
        moby = (unsigned char *)(moby_array_short + ((*entry & 0x7FFF) << 8));
        if (moby == 0) {
            return;
        }
        moby_call_switch_callback(moby, arg1);
        entry += 1;
        if (low == 0xFF || moby_group_last_index_short < group || entry == 0) {
            return;
        }
        if ((s16)entry[-1] < 0 && entry != moby_group_lists_short[group]) {
            return;
        }
    }
}
