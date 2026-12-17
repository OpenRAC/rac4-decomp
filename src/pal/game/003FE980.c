/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_003FE9E8(s32, s32, s32, s32);
extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *buffer);

// If func_003FE9E8 succeeds, clears and frees the block in *slot, empties the slot and returns its result.
s32 func_003FE980__pal(s32 owner, s32 *slot, s32 size) {
    s32 rec = func_003FE9E8(owner, *slot, size, 0);

    if (rec == 0) {
        return 0;
    }
    func_00403308((void *)*slot, 0, size);
    func_00403440((void *)*slot);
    *slot = 0;
    return rec;
}
