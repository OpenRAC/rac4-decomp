/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_L00_00533508(const s8 *left, const s8 *right)
{
    while (*left != 0 && *left == *right) {
        ++left;
        ++right;
    }
    return (u8)*left - (u8)*right;
}
