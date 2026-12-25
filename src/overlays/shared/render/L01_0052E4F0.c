/* cflags: -G0 */
#include "common.h"

extern s32 D_0022FEA0;
extern u8 D_003B3B90[];

/* Points the scene screen's moby source at the fixed record D_003B3B90 and returns it. */
s32 func_L01_0052E4F0(void) {
    D_0022FEA0 = (s32)D_003B3B90;
    return (u32)D_003B3B90;
}
