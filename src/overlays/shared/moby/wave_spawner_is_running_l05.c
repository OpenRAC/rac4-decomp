#include "common.h"
#include "names/levels.h"

/* Returns 1 when the byte at vars+0x2C is set and the byte at +0x2D is clear. */
s64 wave_spawner_is_running_l05(u8 *moby) {
    u8 *vars;
    s32 v;
    s64 r = 0;

    vars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(vars + 0x2C) != 0) {
        v = *(u8 *)(vars + 0x2D) == 0;
        r = v;
    }
    return r;
}
