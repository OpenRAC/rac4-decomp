/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);

/* Packs a message of the given type into a local buffer and copies it to arg0 when it fits in arg1 bytes. */
s32 func_01EACBF0(u8 *arg0, u32 arg1, u32 *arg2, u8 arg3, u16 arg4, u32 arg5) {
    u8 buf[0x200];
    u8 *p = buf;
    u32 n;

    if ((u8)(arg3 - 1) >= 3 && arg3 != 7 && arg3 != 8 && arg3 != 10 && arg3 != 9) {
        return 2;
    }
    *p++ = arg3;
    func_01EA9828(p, arg4);
    p += 2;
    n = 3;
    if (arg3 == 7) {
        func_01EA9828(p, arg5 & 0xFFFF);
        n = 5;
    }
    if (arg1 < n || arg0 == NULL) {
        return 2;
    }
    func_0011A370(arg0, buf, n);
    *arg2 = n;
    return 0;
}
