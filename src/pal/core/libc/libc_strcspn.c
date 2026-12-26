#include "common.h"
#include "names/pal/core.h"

/* Returns the length of the leading part of s that holds no character of reject. */
s32 libc_strcspn(s8 *s, s8 *reject)
{
    s8 *start = s;
    s8 *r;

    while (*s != 0) {
        for (r = reject; *r != 0; r++) {
            if (*s == *r) {
                break;
            }
        }
        if (*r != 0) {
            break;
        }
        s++;
    }
    return s - start;
}
