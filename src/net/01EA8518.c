/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA8688(void *, u8 *, u32, u32 *);
extern s32 func_01EA9950(u8 *arg0, u16 *arg1);

// Reads halfwords at the cursor *arg3 through func_01EA9950 and checks them against the halfword at 0x218 of arg0; returns a status code, 0xC359 on failure.
s32 func_01EA8518(void *arg0, u8 *arg1, u32 arg2, u32 *arg3, u32 *arg4) {
    u16 sp0;
    u16 sp2;
    u32 n;
    s32 r;

    sp0 = 0;
    sp2 = 0;
    func_01EA9950(arg1 + *arg3, &sp0);
    *arg3 += 2;
    if (sp0 != *(u16 *)((u8 *)arg0 + 0x218)) {
        return 0xC359;
    }
    func_01EA9950(arg1 + *arg3, &sp0);
    *arg3 += 2;
    if (sp0 & 0xF) {
        return ((sp0 & 0xF) == 3) ? 0xC35C : 0xC35B;
    }
    if (!(sp0 & 0x8000)) {
        return 0xC35B;
    }
    func_01EA9950(arg1 + *arg3, &sp0);
    *arg3 += 2;
    func_01EA9950(arg1 + *arg3, &sp2);
    *arg3 += 2;
    *arg4 = sp2;
    *arg3 += 4;
    if (arg2 < *arg3) {
        return 0xC359;
    }
    for (n = 0; n < sp0; n++) {
        r = func_01EA8688(arg0, arg1, arg2, arg3);
        if (r != 0) {
            return r;
        }
    }
    return (arg2 < *arg3) ? 0xC359 : 0;
}
