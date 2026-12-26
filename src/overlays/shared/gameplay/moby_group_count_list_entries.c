/* cflags: -fno-gcse */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_array_short[1];
extern s32 moby_group_last_index_short;
extern s32 moby_group_lists_short[];

/* Count valid entries in the selected list. */
s32 moby_group_count_list_entries(s32 index) {
    s32 count = 0;
    s32 byteIndex = index & 0xFF;
    u16 *p = (u16 *)moby_group_lists_short[index];
    s32 flag;

    if (byteIndex != 0xFF && moby_group_last_index_short >= index && p != 0) {
        s32 loopIndex = byteIndex;
        s32 sentinel = 0xFF;
        flag = 0;
        while (moby_array_short[0] + ((*p & 0x7FFF) << 8) != 0) {
            count++;
            p++;
            if (loopIndex == sentinel) break;
            if (flag != 0) break;
            if (p == 0) break;
            if (((s16 *)p)[-1] < 0 && p != (u16 *)moby_group_lists_short[index]) break;
        }
    }
    return count;
}
