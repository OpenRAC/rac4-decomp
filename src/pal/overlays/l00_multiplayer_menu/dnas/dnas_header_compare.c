/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Compares n bytes and returns -1, 0 or 1 for less, equal or greater. */
s32 dnas_header_compare(const u8 *arg0, const u8 *arg1, u32 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        if (arg0[i] < arg1[i]) {
            return -1;
        }
        if (arg0[i] > arg1[i]) {
            return 1;
        }
    }
    return 0;
}
