#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *vehicle_find_mp_menu(int a);
extern s32 moby_value_entries[];
s32 moby_value_count = 0;

/* Stores a value for a moby in the key and value table, adding an entry when the moby has none.
   The table size is not checked. */
void moby_value_set(s32 moby, s32 value) {
    s32 *entry = vehicle_find_mp_menu(moby);
    if (entry == 0) {
        s32 n = moby_value_count;
        moby_value_count = n + 1;
        entry = moby_value_entries + n * 2;
    }
    entry[0] = moby;
    entry[1] = value;
}
