/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern s8 *D_0016E650;
extern char D_0019E360[];
extern char D_0019E370[];
extern s8 *func_0011A700(s8 *, s32);
extern u32 libc_strlen(s8 *);
extern s32 func_01EEDE74(u8 *, s32, char *, ...);
extern void assert_fail(char *, s32);

u32 func_01F0682C__pal(s8 *src, u8 *dst, u32 size) {
    u32 count;
    u32 len;
    u32 i;

    if (src == NULL || dst == NULL) {
        assert_fail(D_0019E360, 0x35);
    }
    count = 0;
    len = libc_strlen(src);
    i = 0;
    if (len >= size) {
        assert_fail(D_0019E360, 0x3B);
    }
    for (; count < size && i < len && src[i] != 0; i++) {
        if (func_0011A700(D_0016E650, src[i]) != NULL) {
            count += func_01EEDE74(dst + count, size - count, D_0019E370, src[i]);
        } else {
            dst[count++] = src[i];
        }
        if (count >= size) {
            assert_fail(D_0019E360, 0x4A);
        }
    }
    dst[count] = 0;
    return count;
}
