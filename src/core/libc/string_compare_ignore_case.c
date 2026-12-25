/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"

extern s32 func_0011A180(s32);

/* Compares two strings ignoring letter case and returns the difference of the first characters
   that differ after case conversion, or 0 if the strings match. */
s32 string_compare_ignore_case(s8 *a, s8 *b) {
    s32 lowered;

    while (*a != 0) {
        lowered = func_0011A180(*a);
        if (lowered != func_0011A180(*b)) {
            break;
        }
        a++;
        b++;
    }
    return func_0011A180((u8)*a) - func_0011A180((u8)*b);
}
