#include "common.h"

extern u8 D_00222EA8;
extern s32 D_00222EB8;
extern s32 D_00222EBC;
extern void *D_0032C400[];

// If a clear is pending, drop bit 0 of the flags of every listed object.
void func_L00_00670778(void) {
    s32 i;
    u8 *p;

    if (D_00222EBC != 0) {
        p = &D_00222EA8;
        D_00222EBC = 0;
        for (i = 0; i < D_00222EB8; i++) {
            *(s16 *)((u8 *)D_0032C400[*p] + 0x3C) &= ~1;
            p++;
        }
    }
}
