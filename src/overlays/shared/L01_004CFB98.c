#include "common.h"
#include "names/level_01.h"

extern u8 *moby_array_short;
extern u8 *moby_array_scan_end_short;

// Counts the 0x100-byte entries tagged 0x2075 whose linked block has a nonzero flag byte at 0x2E7.
s32 func_L01_004CFB98(void) {
    u8 *p;
    s32 n = 0;

    for (p = moby_array_short; p != moby_array_scan_end_short; p += 0x100) {
        if (*(s16 *)(p + 0xBC) == 0x2075) {
            if (*(u8 *)(*(u8 **)(p + 0xAC) + 0x2E7) != 0) {
                n++;
            }
        }
    }
    return n;
}
