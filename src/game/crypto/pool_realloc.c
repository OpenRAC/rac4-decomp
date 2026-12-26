/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/pool_realloc.c at 4400fd65. */

extern s32 *pool_find_record(s32, s32);
extern s32 lib_realloc(s32, s32);
extern s32 pool_track_or_free(s32, s32 *, s32);

// Resizes the block held in *slot to size bytes and updates its bookkeeping record.
s32 pool_realloc(s32 owner, s32 *slot, s32 size) {
    s32 *rec = pool_find_record(owner, *slot);
    s32 block = lib_realloc(*slot, size);

    *slot = block;
    if (block == 0) {
        if (rec != 0) {
            rec[0] = 0;
        }
        return 0x206;
    }
    if (rec == 0) {
        return pool_track_or_free(owner, slot, size);
    }
    rec[0] = block;
    rec[1] = size;
    return 0;
}
