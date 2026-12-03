/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern s32 func_01EA7538(void);
extern s32 func_01EA7AC8(void *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern void func_01EED528(s32 a0);
extern s32 func_01EF57D4(void *, s32, s32);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C8C0[];

/* Fetches a value through func_01EA7AC8 and reports whether the request succeeded. */
s32 func_01EF5700(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    s32 sp0;
    s32 r;

    *arg4 = 0;
    if (func_01EA7538() != 0) {
        func_01F0C090(D_0019C8C0, 0x225);
    }
    r = func_01EA7AC8(*(void **)(arg0 + 0xC), arg1, arg2, &sp0);
    *arg3 = sp0;
    if (r == 0xC356) {
        *arg4 = 1;
    } else if (func_01EF57D4(arg0, arg1, sp0) != 0) {
        *arg4 = 1;
    } else if (r != 0) {
        func_01EED528(0x15);
        return 0;
    }
    return 1;
}
