#include "common.h"
#include "names/level_13.h"
#include "names/levels.h"

extern u32 moby_array_short;
extern u16 *moby_group_lists_short[];

// Set or clear bit 2 of byte 0xBE on each object listed in table group, until an entry has its top bit set.
void moby_group_set_triggered(s32 group, s32 triggered) {
    u16 *first = moby_group_lists_short[group];
    u16 *p;

    if (first != 0) {
        p = first;
        do {
            u32 obj = ((*p & 0x7FFF) << 8) + moby_array_short;
            u8 v;

            if (triggered != 0) {
                v = *(u8 *)(obj + 0xBE) | 4;
            } else {
                v = *(u8 *)(obj + 0xBE) & 0xFB;
            }
            *(u8 *)(obj + 0xBE) = v;
        } while (*(s16 *)p++ >= 0);
    }
}
