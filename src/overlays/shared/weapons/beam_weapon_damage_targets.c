/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005E8398(s32, s32);


/* Calls the same helper with value on each of the first count entries of the array. */
void beam_weapon_damage_targets(s32 *entries, s32 count, s32 value) {
    s32 *entry;
    s32 item;
    s32 left;

    if (count > 0) {
        entry = entries;
        left = count;
        do {
            item = *entry;
            entry += 1;
            func_L00_005E8398(item, value);
            left -= 1;
        } while (left != 0);
    }
}
