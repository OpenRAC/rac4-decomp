/* Not matching yet: BYTES 23/240 (tools/try_func.py func_01ED3F48 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);

void func_01ED3F48(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3) {
    u32 idx;
    u32 s2;
    u8 *s1;

    idx = arg1 & 0x3F;
    s2 = arg3;
    arg3 = arg1 & 0x1FFFFFFF;
    if (arg0 != NULL) {
        s1 = arg0 + (idx << 9) + 0xC;
        if (*(u32 *)(s1 + 4) != 0) {
            if ((u32)((((*(u32 *)s1 & 0x3F) - arg3) & 0x1FFFFFFF) - 1) > 0x0FFFFFFD) {
                *(u32 *)(s1 + 4) = 0;
                *(u32 *)(arg0 + 8) -= 1;
            } else {
                return;
            }
        }
        if ((arg1 & 0x40000000) && (((arg3 - (*(u32 *)(arg0 + 4) & 0x1FFFFFFF)) & 0x40) != 0)) {
            *(u32 *)(arg0 + 4) = arg1;
        }
        *(u32 *)s1 = arg1;
        if (s2 != 0) {
            if (s2 < 0x1F9) {
                func_0011A370(s1 + 8, arg2, s2);
                *(u32 *)(s1 + 4) = s2;
                *(u32 *)(arg0 + 8) += 1;
            }
        }
    }
}
