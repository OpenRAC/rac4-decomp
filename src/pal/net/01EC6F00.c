/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern void func_01EA98C0();
extern void func_0011A370();

/* Reads two words from a packet and, when the second equals the remaining length, copies the payload. */
s32 func_01EC6F00__pal(s32 arg0, s32 arg1, u8 *arg2, u32 arg3) {
    s32 hdr[2];

    if (arg3 >= 9) {
        func_01EA98C0(arg2, &hdr[0]);
        func_01EA98C0(arg2 + 4, &hdr[1]);
        if (hdr[1] == arg3 - 8) {
            func_0011A370(hdr[0], arg2 + 8, hdr[1]);
        }
    }
    return 0;
}
