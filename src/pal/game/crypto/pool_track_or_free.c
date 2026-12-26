/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

extern s32 pool_track(s32, s32, s32, s32);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *buffer);

// If `pool_track` succeeds, clears and frees the block in *slot, empties the slot and returns its result.
s32 pool_track_or_free(s32 owner, s32 *slot, s32 size) {
    s32 rec = pool_track(owner, *slot, size, 0);

    if (rec == 0) {
        return 0;
    }
    mem_set_checked((void *)*slot, 0, size);
    lib_free((void *)*slot);
    *slot = 0;
    return rec;
}
