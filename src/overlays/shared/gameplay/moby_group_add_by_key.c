/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 *moby_array_start;
extern u8 *moby_array_end;
s32 moby_pvar_list_add_unique(s32 arg0, s32 arg1);

/* Adds to the group every class 0x261F or 0x2628 moby whose pvar key (at +0x80 or +0) equals the
   argument, and returns how many were added. */
s32 moby_group_add_by_key(s32 group, s32 key) {
    u8 *moby;
    s32 count;
    s32 moby_index;

    count = 0;
    moby_index = 0;
    for (moby = moby_array_start; moby != moby_array_end; moby += 0x100, moby_index++) {
        if (moby != NULL) {
            if (*(s16 *)(moby + 0xBC) == 0x261F) {
                if ((*(s32 **)(moby + 0xAC))[0x20] == key) {
                    moby_pvar_list_add_unique(group, moby_index);
                    count++;
                }
            } else if (*(s16 *)(moby + 0xBC) == 0x2628) {
                if (**(s32 **)(moby + 0xAC) == key) {
                    moby_pvar_list_add_unique(group, moby_index);
                    count++;
                }
            }
        }
    }
    return count;
}
