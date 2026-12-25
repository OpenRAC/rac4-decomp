/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(const char *, s32);
extern char D_0019C2D8[];
/* Calls the handler with the fixed string and code, then returns one. */
s32 func_01EED500(void) {
    assert_fail(D_0019C2D8, 0xF8);
    return 1;
}
