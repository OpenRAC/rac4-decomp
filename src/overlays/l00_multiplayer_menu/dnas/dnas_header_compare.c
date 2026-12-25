/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

/* Compares count bytes and returns -1, 0 or 1 for less, equal or greater. */
s32 dnas_header_compare(u8 *left, u8 *right, u32 count) {
    u32 i;

    for (i = 0; i < count; i++) {
        if (left[i] < right[i]) {
            return -1;
        }
        if (left[i] > right[i]) {
            return 1;
        }
    }
    return 0;
}
