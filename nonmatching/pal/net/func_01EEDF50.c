/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 9/144 (7 words differ).
 *
 * Best p1.c: BYTES 9/144, seven words. The compiler allocates the pattern pointer to s2 and
 * its length to s3 while retail uses the opposite assignment. Explicit do-while, a named
 * pattern pointer, and disabling the first scheduling pass tied. A combined while condition
 * made the frame larger, and delayed index initialization changed the prologue. A supported
 * source formulation changing the saved-register assignment would unblock it.
 *
 * The three native call targets are 0011AB04, 0011AB04 and 0011AE00. The known caller 01F092E4
 * uses a bounded string record and a fixed pattern. The C uses the shared core length
 * declaration.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EEDF50__pal nonmatching/pal/net/func_01EEDF50.c --diff
 */
#include "core_string.h"

extern s32 func_0011AE00(const char *, const char *, u32);

// Finds the first location where the pattern matches the text.
s32 func_01EEDF50__pal(const char *text, const char *pattern)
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
