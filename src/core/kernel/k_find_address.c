/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124A28 (NTSC-U func_00124A28, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* Returns a pointer to the first word equal to val in the range from p up to end, or null if
   there is none. */
u32 *kFindAddress(u32 *p, u32 *end, u32 val) {
    while (*p != val && p < end) {
        p++;
    }
    return p < end ? p : 0;
}
