/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B4A40 (NTSC-U func_003B4890, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 func_00469C40();
/* Unpacks the source into the destination when both are set and marks the unpacker done. */
s32 image_unpacker_update(s32 *unpacker) {
    s32 state = 1;
    if (unpacker[3] != 0) {
        if (unpacker[4] != 0) {
            func_00469C40((u8 *)unpacker[3], unpacker[4]);
        }
        state = 2;
    }
    unpacker[0] = state;
    return 1;
}
