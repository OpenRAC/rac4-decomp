/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EA98C0(u8 *arg0, u32 *arg1);
extern s32 func_01EABC68(u32 *out);
extern s32 func_01EABCE0(u32 a0, s32 a1);

/* Decodes two words from the buffer, and passes the time difference and the second word to func_01EABCE0. */
s32 func_01EC7DC0(s32 arg0, s32 arg1, u8 *arg2) {
    u32 a;
    u32 now;
    u32 b;
    u32 diff;
    u8 *p;

    func_01EA98C0(arg2, &a);
    p = arg2 + 4;
    func_01EABC68(&now);
    diff = now - a;
    func_01EA98C0(p, &b);
    func_01EABCE0(diff, b);
    return 0;
}
