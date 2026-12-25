/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 x[4]; } Type1;
extern void assert_fail(void *, s32);
extern void func_01F07D98(Type1 *);
extern void func_01F07DC8(Type1 *, s32);
extern void func_01EE7098(s32, s32, s32, s32, Type1 *, s32);
extern char D_0019B460[];
/* Builds a temporary body object (constructed by func_01F07D98), sends the page's request with
   it and destroys it. Asserts that the page is not null. */
void func_01EE6EE0(s32 arg0, s32 arg1, s32 arg2, s32 page, s32 arg4) {
    Type1 body;
    if (page == 0) {
        assert_fail(D_0019B460, 0x3AB);
    }
    func_01F07D98(&body);
    func_01EE7098(page, arg0, arg1, arg2, &body, arg4);
    func_01F07DC8(&body, 2);
}
