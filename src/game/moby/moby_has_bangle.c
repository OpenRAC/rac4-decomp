#include "common.h"
#include "names/game.h"

/* Returns whether the moby's class has an entry for bangle bangle: a bangle table exists and the
   entry is not 0xFF. */
s32 moby_has_bangle(u8 *moby, u8 *bangle) {
    u8 *t = *(u8 **)(moby + 36);
    s16 bangle_count = *(s16 *)(t + 46);
    u8 *p;
    if (bangle_count == 0) {
        return 0;
    }
    p = bangle + ((u32)t + (bangle_count << 4));
    return p[1] != 0xff;
}
