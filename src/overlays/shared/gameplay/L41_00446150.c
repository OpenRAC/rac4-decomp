#include "common.h"

// Call func_L41_004489F0(moby) when pvar+0x18 is set, then store item/item_extra at pvar+0x10/+0x14.

typedef struct Type2 {
    char _p0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

extern void func_L41_004489F0(Type1 *arg0);

/* Removes the pad's display mobys if present, then stores a new item and a second value in its
   pvars. */
void func_L41_00446150(Type1 *pad, s32 item, s32 item_extra) {
    Type2 *pvars = pad->fAC;

    if (pvars->f18 != 0) {
        func_L41_004489F0(pad);
    }
    pvars->f10 = item;
    pvars->f14 = item_extra;
}
