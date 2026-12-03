/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern char D_0019CCF8[];
extern s32 D_0019CE58[];

// Looks up a handle and scans a 25-entry table of 14-byte names for it, storing the paired value through arg3.
s32 func_01EF7140(s32 arg0, void *arg1, const u8 *arg2, s32 *arg3) {
    s32 h;
    s32 i;
    char *p;
    s32 *q;

    h = func_01EE3A18(arg1, arg2);
    if (h != 0) {
        i = 0;
        q = D_0019CE58;
        p = D_0019CCF8;
        do {
            const char *t = p;
            p += 14;
            if (func_0011A8A0((const char *)h, t) == 0) {
                *arg3 = *q;
                return 1;
            }
            i++;
            q++;
        } while (i < 25);
    }
    return 0;
}
