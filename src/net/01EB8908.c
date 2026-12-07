/* cflags: @ee296 -O2 -G0 -falign-jumps=8 */
#include "common.h"

extern s32 func_01EB87A0(u8 *, s32);
extern void func_01EB9880(u8 *, s32 *, u16 *);

/* Fills a bound through func_01EB9880, then calls func_01EB87A0 on each non-empty row until one returns nonzero; 2 for null, else 0. */
s32 func_01EB8908(u8 *arg0) {
    u16 sp0;
    s32 sp4;
    u32 i;
    s32 r;

    sp4 = 0;
    sp0 = 0xFFFE;
    if (arg0 == 0) {
        return 2;
    }
    if (*(s32 *)(arg0 + 0x188) != 0) {
        func_01EB9880(arg0, &sp4, &sp0);
        if (sp0 < *(u16 *)(arg0 + 0x19C) && sp0 != 0xFFFE) {
            i = 0;
            goto test;
        body:
            if (*(s32 *)(sp0 * 4 + *(s32 *)(i * 0x18 + *(s32 *)(arg0 + 0x188))) != 0) {
                r = func_01EB87A0(arg0, i & 0xFF);
                if (r != 0) {
                    return r;
                }
            }
            i++;
        test:
            if (i < *(u32 *)(arg0 + 0x1D8)) {
                goto body;
            }
        }
    }
    return 0;
}
