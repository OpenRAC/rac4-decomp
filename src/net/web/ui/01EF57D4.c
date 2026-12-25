/* cflags: @ee296 -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

extern char *libc_strstr(char *searchee, char *lookfor);
extern char D_0019C8D0[];
extern char D_0019C8D8[];

/* Returns whether either of two end markers appears in the last 1024 bytes of the received text. */
s32 func_01EF57D4(char *connection, char *text, s32 length) {
    s32 window = 0x400;
    s32 start;
    char *p;

    start = (length > window) ? (length - window) : 0;
    p = text + start;
    if (libc_strstr(p, D_0019C8D0) != 0) {
        return 1;
    }
    return libc_strstr(p, D_0019C8D8) != 0;
}
