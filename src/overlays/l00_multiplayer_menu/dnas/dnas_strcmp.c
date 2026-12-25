/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Compares two strings and returns the difference of the first bytes that differ, 0 when equal. */
s32 dnas_strcmp(const s8 *left, const s8 *right)
{
    while (*left != 0 && *left == *right) {
        ++left;
        ++right;
    }
    return (u8)*left - (u8)*right;
}
