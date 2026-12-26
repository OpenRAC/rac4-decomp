#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_005F1208(u128, s32);

/* Returns 1 when the flag at vars+0x0A is set and the point is inside the area in the first word
   of the vars. */
s32 area_moby_contains_point(u8 *moby, u8 *point) {
    u8 *vars;

    vars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(vars + 0xA) == 0) {
        return 0;
    }
    return func_L00_005F1208(*(u128 *)point, *(s32 *)vars) != 0;
}
