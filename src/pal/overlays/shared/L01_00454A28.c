#include "common.h"

extern s32 D_00222E14;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[];

/* Counts the entries of the u16 id list of slot arg0 in D_0028C0E0 up to its end mark or a null object. */
s32 func_L01_00454A28(s32 arg0) {
    u16 *ent;
    s32 count;
    s32 r;

    ent = D_0028C0E0[arg0];
    count = 0;
    while ((arg0 & 0xFF) != 0xFF && arg0 <= D_00222E60 && ent != 0) {
        if ((s16)ent[-1] < 0 && ent != D_0028C0E0[arg0]) {
            break;
        }
        r = D_00222E14 + ((*ent & 0x7FFF) << 8);
        if (r == 0) {
            break;
        }
        count++;
        ent++;
    }
    return count;
}
