/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EEFB08(char *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C588[];
extern char D_0019C598[];

// Counter at +0x2020: when it is positive and not 1, decrement it and return a pointer into the buffer; when it is 1, call the helpers and return NULL; when it is 0 or less, log and return a pointer at the reset value.
void *func_01EF094C(void *arg0) {
    s32 v0;
    s32 v1;

    v1 = *(s32 *)((u8 *)arg0 + 0x2020);
    if (v1 <= 0) {
        func_01F0C090(D_0019C588, 0x6E);
        v1 = *(s32 *)((u8 *)arg0 + 0x2020);
        return (u8 *)arg0 + ((v1 << 8) + v1);
    }
    if (v1 == 1) {
        v0 = func_01EEFB08(D_0019C598);
        if (v0 != 0) {
            func_01EEDCD0(arg0, (void *)v0, 0x101);
        }
        return 0;
    }
    v1 = v1 - 1;
    *(s32 *)((u8 *)arg0 + 0x2020) = v1;
    return (u8 *)arg0 + ((v1 << 8) + v1);
}
