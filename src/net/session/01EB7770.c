/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EBDE60(s32);

/* Calls func_01EBDE60 on the transport of group `group` and returns its result, or 2 for NULL. */
s32 func_01EB7770(s32 *group) {
    s32 result;

    result = 2;
    if (group != NULL) {
        result = func_01EBDE60(*group);
    }
    return result;
}
