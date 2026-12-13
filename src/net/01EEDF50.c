/* cflags: @ee296 -Os -G0 -falign-loops=1 */
#include "common.h"

#include "core_string.h"

extern s32 func_0011AE00(const char *, const char *, u32);

// Finds the first location where the pattern matches the text.
s32 func_01EEDF50(const char *text, const char *pattern)
{
    s32 i = 0;
    s32 n = func_0011AB04(text);
    u32 m = func_0011AB04(pattern);

    if (n > 0) {
        do {
            if (func_0011AE00(text + i, pattern, m) == 0) {
                return i;
            }
        } while (++i < n);
    }
    return -1;
}
