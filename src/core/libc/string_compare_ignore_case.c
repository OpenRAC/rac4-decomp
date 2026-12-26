/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"

extern s32 libc_tolower(s32);

/* Compares two strings ignoring letter case and returns the difference of the first characters
   that differ after case conversion, or 0 if the strings match. */
s32 string_compare_ignore_case(s8 *a, s8 *b) {
    s32 lowered;

    while (*a != 0) {
        lowered = libc_tolower(*a);
        if (lowered != libc_tolower(*b)) {
            break;
        }
        a++;
        b++;
    }
    return libc_tolower((u8)*a) - libc_tolower((u8)*b);
}
