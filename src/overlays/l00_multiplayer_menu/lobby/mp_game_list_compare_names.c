/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_strncmp(s32, s32, s32);

/* Returns whether the 0x40-character name at +0x60 of the first entry sorts after that of the
   second; 0 if either is missing. */
s32 mp_game_list_compare_names(s32 entry_a, s32 entry_b) {
    if ((entry_a != 0) && (entry_b != 0)) {
        return libc_strncmp(entry_a + 0x60, entry_b + 0x60, 0x40) > 0;
    }
    return 0;
}
