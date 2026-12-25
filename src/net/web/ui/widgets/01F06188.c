/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC0];
    s32 f0C0[0x39];
    char _p1A4[0xAC];
    s32 f250;
    char _p254[0x4];
    s32 f258;
    s32 f25C;
};

extern void assert_fail(void *, s32);
extern s32 D_0019E200;

/* Checks the list state for index arg1, reporting each broken invariant, and returns whether arg1 is the field at +0x25C. */
s32 func_01F06188(Type1 *arg0, s32 arg1) {
    if (arg0->f250 >= 0x65) {
        assert_fail(&D_0019E200, 0x290);
    }
    if (arg0->f258 > arg0->f250) {
        assert_fail(&D_0019E200, 0x291);
    }
    if (arg1 >= arg0->f258) {
        assert_fail(&D_0019E200, 0x292);
    }
    if (arg0->f0C0[arg1] == 0) {
        assert_fail(&D_0019E200, 0x293);
    }
    return arg1 == arg0->f25C;
}
