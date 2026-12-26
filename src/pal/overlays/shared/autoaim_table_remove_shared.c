/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 is_multiplayer;
extern u32 D_L00_002449C0[];

// Clears the first table slot that holds the supplied value.
void autoaim_table_remove_shared(u32 value)
{
    s32 i;

    if (is_multiplayer != 1) {
        return;
    }
    i = 0;
    if (D_L00_002449C0[0] == value) {
        D_L00_002449C0[0] = 0;
        return;
    }
next:
    {
        u32 *table;
        u32 *slot;

        if (++i >= 256) {
            return;
        }
        table = D_L00_002449C0;
        slot = table + i;
        if (*slot == value) {
            *slot = 0;
            return;
        }
    }
    goto next;
}
