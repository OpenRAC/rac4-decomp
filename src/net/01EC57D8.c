/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern s32 func_01EA70F8(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01EA7278(s32 arg0, u32 *arg1);
extern s32 func_01EC7018(s32 arg0);
extern s32 D_0016954C[];

/* Checks the size query at arg0 + 0x6C against arg1, retrying through two helpers; 0xCB2C when it stays too small. */
s32 func_01EC57D8(s32 arg0, u32 arg1) {
    u32 sp0;
    s32 s1;
    s32 r;
    s32 e;
    s32 s;

    s1 = arg0 + 0x6C;
    sp0 = 0;
    func_01EA7278(s1, &sp0);
    if (sp0 < arg1) {
        r = func_01EC7018(arg0);
        if (r != 0) {
            return r;
        }
        e = func_01EA70F8(s1, 1, D_0016954C[0]);
        if (e != 0) {
            return e;
        }
        func_01EA7278(s1, &sp0);
        s = 0xCB2C;
        if (sp0 < arg1) {
            return s;
        }
    }
    return 0;
}
