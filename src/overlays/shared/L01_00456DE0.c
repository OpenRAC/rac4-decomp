#include "common.h"

extern s32 func_L00_005F8E68(u8 *p);

/* Returns 1 when func_L00_005F8E68 returns 1, or arg0 is null, or its state byte is 4, 0xFD or 0xFE; else 0. */
s32 func_L01_00456DE0(u8 *arg0) {
    s32 var_v0;
    u8 temp_v1;

    var_v0 = 0;
    if ((func_L00_005F8E68(arg0) == 1) || ((temp_v1 = arg0[0x20]) == 4) || (arg0 == 0) || (temp_v1 == 0xFE) || (temp_v1 == 0xFD)) {
        var_v0 = 1;
    }
    return var_v0;
}
