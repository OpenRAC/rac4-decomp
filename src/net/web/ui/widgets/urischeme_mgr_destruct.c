/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 func_0015DB88(s32);

/* Deletes the object when bit 0 of flag is set. */
void urischeme_mgr_destruct(s32 arg0, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    if (temp_a1 != 0) {
        func_0015DB88(arg0);
    }
}
