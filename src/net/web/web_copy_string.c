/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/net.h"

extern char D_0019C3A8[];

/* Copies a string into a buffer of at most size bytes; logs when an argument is bad or the copy was cut short. */
char *web_copy_string(char *dst, char *src, u32 size) {
    u32 i = 0;
    char *p;
    char *q;

    if (src == 0) {
        assert_fail(D_0019C3A8, 0x1E);
    }
    if (dst == 0) {
        assert_fail(D_0019C3A8, 0x1F);
    }
    if (size > 0x9FFF) {
        assert_fail(D_0019C3A8, 0x20);
    }
    goto test;
store:
    *p = *(u8 *)q;
test:
    p = dst + i;
    if (i >= size) {
        p[-1] = 0;
        assert_fail(D_0019C3A8, 0x28);
        return dst;
    }
    q = src + i;
    i++;
    if (*q != 0) {
        goto store;
    }
    *p = 0;
    return dst;
}
