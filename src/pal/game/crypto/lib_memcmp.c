/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F77B0. */
#include "common.h"
#include "names/pal/game.h"

/* Compares `count` bytes and returns the difference of the first that differ, 0 when equal. */
s32 lib_memcmp(const u8 *left, const u8 *right, u32 count)
{
    while (count-- != 0) {
        if (*left != *right) {
            return *left - *right;
        }
        ++left;
        ++right;
    }
    return 0;
}
