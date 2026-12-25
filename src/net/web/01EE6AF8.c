/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 func_01EF081C(s32, s32);
s32 assert_fail(void *, s32);
extern s32 D_0019B460[];

/* Pushes an address onto the page's history. Returns 1. */
s32 func_01EE6AF8(s32 page, s32 url) {
    if (url == 0) {
        assert_fail(D_0019B460, 0x30D);
    }
    func_01EF081C(page + 0x3AD8, url);
    return 1;
}
