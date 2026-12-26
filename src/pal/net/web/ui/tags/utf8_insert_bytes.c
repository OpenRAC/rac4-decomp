/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 libc_strlen(u8 *);
extern void assert_fail(char *, s32);
extern void libc_memmove(u8 *, u8 *, s32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_strcat(u8 *, u8 *);
extern char str_utf8_util_cpp[];

// Inserts n bytes of src into the string dst (capacity cap) at position pos; appends src when pos is at the end; returns pos + n.
s32 utf8_insert_bytes(u8 *dst, s32 cap, u8 *src, s32 n, s32 pos) {
    u8 *at = dst + pos;
    s32 len = libc_strlen(dst);

    if (len < pos) {
        assert_fail(str_utf8_util_cpp, 0xA3);
    }
    if (len + n >= cap) {
        assert_fail(str_utf8_util_cpp, 0xA4);
    }
    if (pos < len) {
        libc_memmove(dst + (pos + n), at, len - pos);
        libc_memcpy(at, src, n);
        dst[pos + n + (len - pos)] = 0;
    } else {
        libc_strcat(dst, src);
    }
    return pos + n;
}
