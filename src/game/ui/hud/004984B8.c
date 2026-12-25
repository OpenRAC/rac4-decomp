#include "common.h"

extern s32 func_00498540(s32, s32);
extern s32 D_003D8CF0[];

/* Returns the index of the first of 15 button tests that matches the mask, with entries of value
   0x100 reported as 13; 0 if none match. */
s32 func_004984B8(s32 mask) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if (func_00498540(mask, i) != 0) {
            if (D_003D8CF0[i] != 0x100) {
                return i;
            }
            return 13;
        }
    }
    return 0;
}
