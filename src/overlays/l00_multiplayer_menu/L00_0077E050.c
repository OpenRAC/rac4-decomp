#include "common.h"

/* Set flags on D_00220D14 and call func_0011A370 when field conditions are met. */
extern void func_0011A370(u8 *, u8 *, s32);
extern void *D_00220D14;
extern void *D_0021DD74;
extern s32 D_0021DD78;

void func_L00_0077E050(void *arg0, void *arg1) {
    u8 *p;
    s32 v1;
    s32 *q;

    if (arg1 == 0)
        goto set2;
    v1 = *(s32 *)((u8 *)arg1 + 0x10);
    if (v1 == 0) {
        p = (u8 *)D_00220D14;
        p[0x5C] = 1;
        p[0x5D] = 0;
        q = (s32 *)((u8 *)arg1 + 0xC);
        v1 = *q;
        if (v1 <= 0x10000) {
            D_0021DD78 = v1;
            func_0011A370(D_0021DD74, *(u8 **)((u8 *)arg1 + 8), *q);
        } else {
            D_0021DD78 = 0;
        }
        return;
    }
    if (v1 == 2)
        goto set2;
    return;
set2:
    {
        u8 *r = (u8 *)D_00220D14;
        r[0x5D] = 1;
        r[0x5C] = 0;
    }
}
