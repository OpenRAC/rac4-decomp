/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern char *libc_strstr(char *searchee, char *lookfor);
extern void func_01EED528(s32 arg0);
extern void *func_01F07100();
extern s32 func_01F07300();
extern void assert_fail(const char *, s32);
extern u8 D_0019B460[];
extern char D_0019B690[];

/* Looks for a marker in an address and, when found, checks whether the current page has an
   element named by the text before it (15 bytes at most); sets error 0x20 if not. Returns that
   element, or 0. */
s32 func_01EE8090(s32 page, char *url) {
    typedef struct { char b[15]; } Rec;
    Rec buf;
    char *marker;
    s32 prefix_length;
    s32 element;

    element = 0;
    marker = libc_strstr(url, D_0019B690);
    if (marker != 0) {
        prefix_length = marker - url;
        if (prefix_length >= 0xF) {
            assert_fail(D_0019B460, 0x74D);
        }
        buf = *(Rec *)url;
        buf.b[prefix_length] = 0;
        element = func_01F07300(func_01F07100(), &buf);
        if (element == 0) {
            func_01EED528(0x20);
        }
    }
    return element;
}
