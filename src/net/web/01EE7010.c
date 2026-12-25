/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019B460[];

extern void func_01EE7260(s32, s32, s32, s32, void *);
extern void func_01F07F20(void **a0);
extern void func_01F07F50(void **arg0, s32 arg1);
extern void assert_fail(const char *, s32);

/* Builds a temporary body object (constructed by func_01F07F20), sends the page's request with
   it and destroys it. Asserts that the page is not null. */
void func_01EE7010(s32 arg0, s32 arg1, s32 arg2, s32 page)
{
    u8 body[0x10];

    if (page == 0) {
        assert_fail(D_0019B460, 0x3CB);
    }
    func_01F07F20((void **)body);
    func_01EE7260(page, arg0, arg1, arg2, body);
    func_01F07F50((void **)body, 2);
}
