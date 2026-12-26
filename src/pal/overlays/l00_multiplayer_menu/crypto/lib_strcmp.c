/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

s32 dnas_strcmp(const s8 *left, const s8 *right)
{
    while (*left != 0 && *left == *right) {
        ++left;
        ++right;
    }
    return (u8)*left - (u8)*right;
}

s32 lib_strcmp(const s8 *left, const s8 *right)
{
    return dnas_strcmp(left, right);
}
