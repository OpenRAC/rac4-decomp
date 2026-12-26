/* cflags: -O2 -G8 -fno-strength-reduce */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_0021E6B4;
extern u32 autoaim_table[];

// Clears the first table slot that holds the supplied value.
void autoaim_table_remove_shared(u32 value)
{
    s32 i;

    if (D_0021E6B4 != 1) {
        return;
    }
    i = 0;
    if (autoaim_table[0] == value) {
        autoaim_table[0] = 0;
        return;
    }
next:
    {
        u32 *table;
        u32 *slot;

        if (++i >= 256) {
            return;
        }
        table = autoaim_table;
        slot = table + i;
        if (*slot == value) {
            *slot = 0;
            return;
        }
    }
    goto next;
}
