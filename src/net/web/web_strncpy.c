/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_svostring_cpp[];
extern void assert_fail(char *, s32);

/* Copies a string into a buffer of `n` bytes, always terminating it, and asserts that the
   arguments are valid. Returns the destination. */
char *web_strncpy(char *dst, const char *src, u32 n) {
    u32 i = 0;
    if (src == 0) {
        assert_fail(str_svostring_cpp, 0x44);
    }
    if (dst == 0) {
        assert_fail(str_svostring_cpp, 0x45);
    }
    if (n == 0) {
        assert_fail(str_svostring_cpp, 0x48);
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
