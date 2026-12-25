#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_array_short;
extern s32 D_222D60;
extern u16 *D_28BFE0[];
extern void func_L01_0064EA50(unsigned char *object, s32 arg1);

// Walks the u16 id list of slot group in D_28BFE0, calling func_L01_0064EA50 on each referenced object until a stop condition.
void moby_group_for_each(s32 group, s32 arg1) {
    u16 *entry;
    s32 low;
    unsigned char *moby;

    if (group == -1 || group == 0xFF) {
        return;
    }
    low = group & 0xFF;
    entry = D_28BFE0[group];
    if (low == 0xFF || D_222D60 < group || entry == 0) {
        return;
    }
    for (;;) {
        moby = (unsigned char *)(moby_array_short + ((*entry & 0x7FFF) << 8));
        if (moby == 0) {
            return;
        }
        func_L01_0064EA50(moby, arg1);
        entry += 1;
        if (low == 0xFF || D_222D60 < group || entry == 0) {
            return;
        }
        if ((s16)entry[-1] < 0 && entry != D_28BFE0[group]) {
            return;
        }
    }
}
