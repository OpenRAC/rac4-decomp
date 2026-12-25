/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "l00_menu_methods.h"
#include "names/pal/level_00.h"

/* Removes an entry by shifting later records down one slot. */
s32 func_L00_0053A4D8(s32 index)
{
    if (index < range_table_count[0]) {
        s32 cursor = index;
        s32 next = cursor + 1;
        for (; next < range_table_count[0]; ++next) {
            L00MenuMethodEntry *destination = &range_table[cursor];
            L00MenuMethodEntry *source = &range_table[cursor + 1];
            cursor = next;
            *destination = *source;
        }
        --range_table_count[0];
        return 0;
    }
    return 1;
}
