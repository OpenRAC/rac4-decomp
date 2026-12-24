/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011AB04(u8 *);
extern void func_01F0C090(char *, s32);
extern void func_0011A41C(u8 *, u8 *, s32);
extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern char D_0019D7D0[];

// Inserts n bytes of src into the string dst (capacity cap) at position pos; appends src when pos is at the end; returns pos + n.
s32 func_01EFCFDC__pal(u8 *dst, s32 cap, u8 *src, s32 n, s32 pos) {
    u8 *at = dst + pos;
    s32 len = func_0011AB04(dst);

    if (len < pos) {
        func_01F0C090(D_0019D7D0, 0xA3);
    }
    if (len + n >= cap) {
        func_01F0C090(D_0019D7D0, 0xA4);
    }
    if (pos < len) {
        func_0011A41C(dst + (pos + n), at, len - pos);
        func_0011A370(at, src, n);
        dst[pos + n + (len - pos)] = 0;
    } else {
        func_0011A5D0(dst, src);
    }
    return pos + n;
}
