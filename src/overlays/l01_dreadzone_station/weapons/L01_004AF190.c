#include "common.h"

extern u8 D_00171B40[];

/* Returns 1 if arg matches any nonzero byte among four at +0x29 of a global table. */
s32 func_L01_004AF190(s32 arg) {
    s32 i = 0;
    u8 *base = D_00171B40;
    u8 *p = base + 0x29;
    do {
        u8 v = *p;
        i++;
        if (v != 0) {
            if (v == arg) {
                return 1;
            }
        }
        p++;
    } while (i < 4);
    return 0;
}
