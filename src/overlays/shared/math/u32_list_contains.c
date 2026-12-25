#include "common.h"
#include "names/levels.h"

/* Returns 1 if target is among the first count words of values, else 0. */
s32 u32_list_contains(const u32 *values, s32 count, u32 target)
{
    s32 i;
    for (i = 0; i < count; ++i, ++values) {
        if (*values == target)
            return 1;
    }
    return 0;
}
