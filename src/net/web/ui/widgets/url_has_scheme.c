/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strstr(char *searchee, char *lookfor);
extern void assert_fail(const char *, s32);
extern char str_http_utils_cpp[];
extern char url_colon_separator[];

typedef struct Type1 {
    char b[15];
} __attribute__((packed)) Type1;

/* Copies the 15-byte record at arg0 to a local, ends it at the match offset, and returns 1 if the search string is found. */
s32 url_has_scheme(char *arg0) {
    Type1 buf;
    char *p;
    s32 n;
    s32 ret = 0;

    p = libc_strstr(arg0, url_colon_separator);
    n = p - arg0;
    if (p != NULL) {
        if (n >= 0xF) {
            assert_fail(str_http_utils_cpp, 0x14E);
        }
        buf = *(Type1 *)arg0;
        buf.b[n] = 0;
        ret = 1;
    }
    return ret;
}
