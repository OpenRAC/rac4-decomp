/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 bn_new();                            /* extern */
s32 bn_copy(s32, s32);                    /* extern */

/* Returns a new copy of a bignum, or 0 if allocation fails. */
s32 bn_dup(s32 source) {
    s32 copy;

    copy = bn_new();
    if (copy == 0) {
        return 0;
    }
    return bn_copy(copy, source);
}
