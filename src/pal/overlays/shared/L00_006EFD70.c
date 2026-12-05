#include "common.h"

extern s32 D_001721F0[];
extern u8 *func_0053DE30(void);
extern void func_00453F30(void *, const void *, u32);

s32 func_L00_006EFD70(s32 arg0, s32 arg1, s32 arg2, u32 *arg3)
{
    s32 n = ((*arg3 >> 4) & 0x3F) + 12;

    if (D_001721F0[0] != arg2) {
        u8 *p = func_0053DE30();
        func_00453F30(p, arg3, n);
        *(s32 *)(p + 0x50) = -1;
    }
    return n;
}
