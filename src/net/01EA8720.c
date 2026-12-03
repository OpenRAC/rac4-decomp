/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA9800(u8 *arg0, u8 *arg1);
extern s32 func_01EA9950(u8 *arg0, u16 *arg1);

typedef struct { union { u64 v; u32 w[2]; } u; } __attribute__((packed)) Unal8;

// Skips the length-prefixed header at the cursor *arg3, reads three halfwords, and copies an 8-byte payload to arg4 when they are 1, 1, 4; 0xC35A when the cursor passes arg2.
s32 func_01EA8720(void *arg0, u8 *arg1, u32 arg2, u32 *arg3, u8 *arg4, u32 *arg5) {
    u8 sp0;
    u16 sp2;
    u16 sp4;
    u16 sp6;

    sp2 = 0;
    sp4 = 0;
    sp6 = 0;
    sp0 = 0;
    if (*arg5 >= 0x10) {
        return 0;
    }
    for (;;) {
        func_01EA9800(arg1 + *arg3, &sp0);
        *arg3 += 1;
        if (sp0 & 0xC0) {
            *arg3 += 1;
            break;
        }
        if (sp0 == 0) {
            break;
        }
        *arg3 += sp0;
    }
    if (arg2 < *arg3) {
        return 0xC35A;
    }
    func_01EA9950(arg1 + *arg3, &sp2);
    *arg3 += 2;
    func_01EA9950(arg1 + *arg3, &sp4);
    *arg3 += 6;
    func_01EA9950(arg1 + *arg3, &sp6);
    *arg3 += 2;
    if (sp2 == 1 && sp4 == 1 && sp6 == 4) {
        *(Unal8 *)arg4 = *(Unal8 *)(arg1 + *arg3);
        *arg5 += 1;
    }
    *arg3 += sp6;
    return (arg2 < *arg3) ? 0xC35A : 0;
}
