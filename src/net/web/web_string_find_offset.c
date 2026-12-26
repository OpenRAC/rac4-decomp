/* cflags: @ee296 -Os -G0 -falign-loops=1 */
#include "common.h"

#include "core_string.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strncmp(const char *, const char *, u32);

// Finds the first location where the pattern matches the text.
s32 web_string_find_offset(const char *text, const char *pattern)
{
    s32 i = 0;
    s32 n = libc_strlen(text);
    u32 m = libc_strlen(pattern);

    if (n > 0) {
        do {
            if (libc_strncmp(text + i, pattern, m) == 0) {
                return i;
            }
        } while (++i < n);
    }
    return -1;
}
