/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/003FEB00.c at 4400fd65. */

extern s32 *func_003FEBB8(s32, s32);
extern s32 lib_realloc(s32, s32);
extern s32 func_003FE980(s32, s32 *, s32);

// Resizes the block held in *slot to size bytes and updates its bookkeeping record.
s32 func_003FEB00(s32 owner, s32 *slot, s32 size) {
    s32 *rec = func_003FEBB8(owner, *slot);
    s32 block = lib_realloc(*slot, size);

    *slot = block;
    if (block == 0) {
        if (rec != 0) {
            rec[0] = 0;
        }
        return 0x206;
    }
    if (rec == 0) {
        return func_003FE980(owner, slot, size);
    }
    rec[0] = block;
    rec[1] = size;
    return 0;
}
