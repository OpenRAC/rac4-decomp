/* cflags: -fno-cse-follow-jumps */
#include "common.h"

extern s32 D_00222E14;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[2];
extern u16 *D_00222EE0__pal;
extern u16 D_00222EE4;
extern u8 *D_00222EE8;
extern s32 func_L01_00596648(u8 **, u8 *);

/* Starts a walk of the id list of slot arg1 in D_0028C0E0: stores its first object in *out and hands it to func_L01_00596648 depending on the two flags and the object's sign bit at 0x20. */
s32 func_L01_00596560(u8 **out, s32 slot, s32 arg2, s32 arg3) {
    u16 **tbl = D_0028C0E0;
    u16 id;
    s32 neg;

    if (slot < 0 || slot > D_00222E60) {
        *out = 0;
        return -1;
    }
    *out = 0;
    D_00222EE8 = 0;
    D_00222EE0__pal = tbl[slot];
    if (D_00222EE0__pal == 0) {
        return -1;
    }
    id = *D_00222EE0__pal & 0x7FFF;
    D_00222EE4 = id;
    D_00222EE8 = (u8 *)(D_00222E14 + (id << 8));
    *out = D_00222EE8;
    neg = (s8)D_00222EE8[0x20] < 0;
    if (arg2 == 0) {
        if (arg3 == 0 && !neg) {
            return 0;
        }
        return func_L01_00596648(out, D_00222EE8);
    }
    if (arg3 != 0 && !neg) {
        return func_L01_00596648(out, D_00222EE8);
    }
    return 0;
}
