/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* Returns 0 when offset is among the first count entries of arr, else 1. */
s32 dnas_offset_not_listed_b(s32 offset, s32 count, s32 *listed) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (offset == *listed++) {
            return 0;
        }
    }
    return 1;
}
