#include "common.h"
#include "names/levels.h"

/* Returns the number of filled lock-on target slots. */
s32 walker_target_count(s32 unused, char *vars) {
    s32 *target;
    s32 count;
    s32 i;

    target = (s32 *)(vars + 0x378);
    count = 0;
    i = 5;
    do {
        s32 v = *target;
        target += 1;
        i -= 1;
        if (v != 0) {
            count += 1;
        }
    } while (i >= 0);
    return count;
}
