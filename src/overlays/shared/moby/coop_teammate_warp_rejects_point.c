/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
#include "names/levels.h"
typedef long long s128; typedef unsigned long long u128;
s32 func_0054A368(s128, s32);                       /* extern */

/* Returns 1 when the flag at vars+0x14 is set and the point is not reported by func_0054A368 for
   the value at vars+0. */
s32 coop_teammate_warp_rejects_point(void *moby, s128 *point) {
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    if (M2C_FIELD(vars, u8 *, 0x14) == 0) {
        return 0;
    }
    return func_0054A368(*point, M2C_FIELD(vars, s32 *, 0)) == 0;
}
