#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 if the decoded content has ended: no bytes are left, or the next two bytes are zero,
   which it skips. */
s32 asn1_check_infinite_end(void **cursor, s64 remaining) {
    void *p;

    if (remaining <= 0) {
        return 1;
    }
    if (remaining >= 2) {
        p = *cursor;
        if (((*(u8 *)((s8 *)(p) + (0))) == 0) && ((*(u8 *)((s8 *)(p) + (1))) == 0)) {
            *cursor = p + 2;
            return 1;
        }
    }
    return 0;
}
