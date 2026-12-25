#include "common.h"

s32 func_L01_003C9C18(u8 *a0);

/* Sets byte 0x7F of the moby's pvars when func_L01_003C9C18 reports true for it. */
void func_L01_003C9CF0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (func_L01_003C9C18(moby)) {
        vars[0x7F] = 1;
    }
}
