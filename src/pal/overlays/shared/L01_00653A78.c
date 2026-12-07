#include "common.h"

extern s32 D_00222E14;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[];
extern s32 func_L01_0064E8F0(void *);

/* Returns 0 when one object of the u16 id list of slot arg0 in D_0028C0E0 fails func_L01_0064E8F0, else 1. */
s32 func_L01_00653A78(s32 arg0) {
    u16 *ent;
    s32 r;

    if (arg0 == -1) {
        return 1;
    }
    if (arg0 == 0xFF) {
        return 1;
    }
    ent = D_0028C0E0[arg0];
    while ((arg0 & 0xFF) != 0xFF && arg0 <= D_00222E60 && ent != 0) {
        if ((s16)ent[-1] < 0 && ent != D_0028C0E0[arg0]) {
            break;
        }
        r = D_00222E14 + ((*ent & 0x7FFF) << 8);
        if (r == 0) {
            break;
        }
        if (!func_L01_0064E8F0((void *)r)) {
            return 0;
        }
        ent++;
    }
    return 1;
}
