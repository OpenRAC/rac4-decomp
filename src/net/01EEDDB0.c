/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

extern char D_0019C3A8[];
extern void func_01F0C090(char *, s32);

char *func_01EEDDB0(char *dst, const char *src, u32 n) {
    u32 i = 0;
    if (src == 0) {
        func_01F0C090(D_0019C3A8, 0x44);
    }
    if (dst == 0) {
        func_01F0C090(D_0019C3A8, 0x45);
    }
    if (n == 0) {
        func_01F0C090(D_0019C3A8, 0x48);
    }
    for (;;) {
        char *p = dst + i;
        const char *s;
        if (i >= n) {
            p[-1] = 0;
            break;
        }
        s = src + i;
        i++;
        if (*s == 0) {
            *p = 0;
            break;
        }
        *p = *s;
    }
    return dst;
}
