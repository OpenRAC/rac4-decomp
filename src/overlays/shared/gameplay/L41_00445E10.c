/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_41.h"

extern u8 *moby_array_start;
extern u8 *moby_array_end;
s32 func_L41_00445DA0(s32 arg0, s32 arg1);

/* Adds to the group every class 0x261F or 0x2628 moby whose pvar key (at +0x80 or +0) equals the
   argument, and returns how many were added. */
s32 func_L41_00445E10(s32 group, s32 key) {
    u8 *moby;
    s32 count;
    s32 moby_index;

    count = 0;
    moby_index = 0;
    for (moby = moby_array_start; moby != moby_array_end; moby += 0x100, moby_index++) {
        if (moby != NULL) {
            if (*(s16 *)(moby + 0xBC) == 0x261F) {
                if ((*(s32 **)(moby + 0xAC))[0x20] == key) {
                    func_L41_00445DA0(group, moby_index);
                    count++;
                }
            } else if (*(s16 *)(moby + 0xBC) == 0x2628) {
                if (**(s32 **)(moby + 0xAC) == key) {
                    func_L41_00445DA0(group, moby_index);
                    count++;
                }
            }
        }
    }
    return count;
}
