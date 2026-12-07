/* cflags: -G8 */
#include "common.h"

extern s32 func_L01_00524350();
extern u8 *D_222990;
extern u8 *D_2302D0[];

/* Return whether the entry's object passes the check and its value at +0x14 is at least 2. */
s32 func_L01_005243A8(s32 arg0) {
    u8 *entry;
    s16 *p;

    if (*(s16 *)(D_2302D0[0] + 0x86) == 0x13) {
        entry = *(u8 **)&D_222990[(arg0 << 5) + 0x1C];
        p = (s16 *)(*(u8 **)(*(u8 **)(entry + 4) + 0x70) + 0x40);
        if (func_L01_00524350(arg0, *(u8 **)(entry + 4)) != 0) {
            if (p[10] >= 2) {
                return 1;
            }
        }
    }
    return 0;
}
