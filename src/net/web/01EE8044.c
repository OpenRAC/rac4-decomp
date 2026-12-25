/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B1C];
    s32 f5B1C;
};

s32 assert_fail(void *, s32);
extern s32 D_0019B460[];

/* Stores the object at 0x5B1C of the page, asserting that none is set. */
void func_01EE8044(WebPage *page, s32 object) {
    if (page->f5B1C != 0) {
        assert_fail(D_0019B460, 0x731);
    }
    page->f5B1C = object;
}
