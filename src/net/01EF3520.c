/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011AE00(char *, char *, s32);
extern s32 func_01EE38EC(s32 *arg0);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3A98(void *arg0);
extern s32 func_01EE3AC0(void *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C6B8[];

/* Collects the chain entries at arg0 whose name matches arg1 into arg2, up to arg3 of them; returns the count */
s32 func_01EF3520(s32 arg0, char *arg1, s32 *arg2, s32 arg3) {
    s32 cnt;
    s32 res;

    if (arg0 == 0) {
        func_01F0C090(D_0019C6B8, 0x161);
    }
    if (arg2 == 0) {
        func_01F0C090(D_0019C6B8, 0x162);
    }
    if (arg3 <= 0) {
        func_01F0C090(D_0019C6B8, 0x163);
    }
    func_0011A518(arg2, 0, arg3 * 4);
    res = func_01EE3AC0((void *)arg0);
    if (res != 0) {
        cnt = 0;
        for (arg0 = func_01EE3960((void *)arg0); arg0 != 0; arg0 = func_01EE38EC((s32 *)arg0)) {
            if (func_01EE3A98((void *)arg0) != 0 && func_0011AE00(arg1, (char *)func_01EE3A98((void *)arg0), 0x100) == 0) {
                if (cnt < arg3) {
                    *arg2 = arg0;
                }
                arg2++;
                cnt++;
            }
        }
        if (arg3 < cnt) {
            func_01F0C090(D_0019C6B8, 0x186);
            return arg3;
        }
        return cnt;
    }
    return res;
}
