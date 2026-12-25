/* Not matching yet: BYTES 187/348 (72 words differ) (tools/try_func.py func_01F0682C --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern char D_0019E360[];
extern char D_0019E370[];
extern char *D_0016E650;
extern s32 func_0011AB04(char *);
extern char *func_0011A700(char *, s32);
extern s32 func_01EEDE74(u8 *buf, s32 size, s32 fmt, ...);
extern void func_01F0C090(const char *, s32);

/* Copies a string into a buffer, writing the characters of a given set in escaped form; returns the length written. */
u32 func_01F0682C(char *src, char *dst, u32 size)
{
    u32 n = 0;
    u32 i = 0;
    u32 len;

    if (src == NULL || dst == NULL) {
        func_01F0C090(D_0019E360, 0x35);
    }
    len = func_0011AB04(src);
    if (len >= size) {
        func_01F0C090(D_0019E360, 0x3B);
    }
    while (n < size && i < len && src[i] != 0) {
        char c = src[i++];

        if (func_0011A700(D_0016E650, c)) {
            n += func_01EEDE74((u8 *)dst + n, size - n, (s32)D_0019E370, c);
        } else {
            dst[n] = c;
            n++;
        }
        if (n >= size) {
            func_01F0C090(D_0019E360, 0x4A);
        }
    }
    dst[n] = 0;
    return n;
}
