#include "common.h"
/* Returns 1 when the moby's class is 0x2073, 0x24AE, 0x2639 or 0x263B. */
s32 func_L01_00596F28(const u8 *moby)
{
    switch (*(const s16 *)(moby + 0xBC)) {
    case 0x2073:
    case 0x24AE:
    case 0x2639:
    case 0x263B:
        return 1;
    }
    return 0;
}
