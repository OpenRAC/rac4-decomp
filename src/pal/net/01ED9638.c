/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01ED92C8(void);
extern s32 (*D_0019955C)(s32);
extern u8 D_001B0000[];
extern u8 D_001B79B0[];
extern s32 func_01ED94F0(u8 *, s32);
extern void func_0011A518(u8 *, s32, s32);

s32 func_01ED9638__pal(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8) {
    s32 index;
    u8 *p;
    s32 flags;
    s32 result;

    index = func_01ED92C8();
    if (!arg7)
        return -21;
    if (!arg0)
        return -21;
    if (!arg5)
        return -21;
    if (arg4)
        return -21;
    if ((u32)arg6 >= 5)
        return -21;
    if ((u32)arg2 >= 2)
        return -21;
    if ((u32)index >= 32)
        return -23;
    if (D_0019955C(arg5) != *(s32 *)(D_001B0000 + (arg2 << 2) + 0x7990))
        return -21;
    p = D_001B79B0 + (((index << 1) + index) << 4);
    flags = *(s32 *)(p + 0x24);
    *(s32 *)(p + 0xC) = index;
    *(s32 *)(p + 0x18) = arg7;
    *(s32 * *)(p + 0x1C) = arg8;
    *(s32 *)(p + 0x20) = arg5;
    *(s32 *)(p + 0x24) = (flags & -16) | (arg6 & 15);
    *(s32 *)p = arg2;
    *(s32 *)(p + 0x10) = arg3;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x28) = 0;
    result = func_01ED94F0(p, arg1);
    if (result != 0) {
        func_0011A518(p, 0, 48);
        return result;
    }
    *(u8 **)arg0 = p;
    *(s32 *)(p + 4) = 1;
    return 0;
}
