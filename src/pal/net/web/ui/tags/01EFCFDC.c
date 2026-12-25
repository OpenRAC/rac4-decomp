/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern s32 libc_strlen(u8 *);
extern void assert_fail(char *, s32);
extern void func_0011A41C(u8 *, u8 *, s32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern char D_0019D7D0[];

// Inserts n bytes of src into the string dst (capacity cap) at position pos; appends src when pos is at the end; returns pos + n.
s32 func_01EFCFDC__pal(u8 *dst, s32 cap, u8 *src, s32 n, s32 pos) {
    u8 *at = dst + pos;
    s32 len = libc_strlen(dst);

    if (len < pos) {
        assert_fail(D_0019D7D0, 0xA3);
    }
    if (len + n >= cap) {
        assert_fail(D_0019D7D0, 0xA4);
    }
    if (pos < len) {
        func_0011A41C(dst + (pos + n), at, len - pos);
        libc_memcpy(at, src, n);
        dst[pos + n + (len - pos)] = 0;
    } else {
        func_0011A5D0(dst, src);
    }
    return pos + n;
}
