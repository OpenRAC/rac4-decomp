#include "common.h"

/* Returns 1 when the moby's class is 0x10E, 0xE7D, 0x1BC3 or 0x2692. */
s32 func_L01_005917A0(const u8 *moby)
{
    switch (*(const s16 *)(moby + 0xBC)) {
    case 0x10E:
    case 0xE7D:
    case 0x1BC3:
    case 0x2692:
        return 1;
    default:
        return 0;
    }
}
