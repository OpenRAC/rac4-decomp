#include "common.h"
#include "names/levels.h"

/* Returns how many of the four join slots hold a pad. */
s32 mp_join_player_count(s32 menu) {
    s32 *p = (s32 *)(menu + 0x264);
    s32 count = 0;
    s32 i = 3;
    do {
        s32 v = *p;
        s32 inc = count + 1;
        p++;
        i--;
        count = (~v != 0) ? inc : count;
    } while (i >= 0);
    return count;
}
