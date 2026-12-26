/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 match_rules;

// Counts how many of the 20 flag bits stored at offset 0x3C of the object pointed to by `match_rules` are set.
s32 match_rules_count_enabled_items(void) {
    s32 count = 0;
    s32 i = 0;
    s32 base = match_rules;
    s32 flags = *(s32 *)(base + 0x3C);

    do {
        s32 mask = 1 << i;
        s32 inc = count + 1;
        s32 bit = flags & mask;
        i++;
        count = (bit != 0) ? inc : count;
    } while (i < 0x14);

    return count;
}
