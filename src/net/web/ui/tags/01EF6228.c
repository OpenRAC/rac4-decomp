/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x4];
    s32 f4;
};
struct Type1 {
    s32 f0;
    char _p4[0x7C];
    Type2 *f80;
};

void assert_fail(void *, s32);
extern s32 D_0019CAD0;

/* Asserts that the widget, its input and the argument are set, then returns 1. */
s32 func_01EF6228(Type1 *widget, s32 page) {
    s32 input;

    input = widget->f80->f4;
    if (widget->f0 == 0) {
        assert_fail(&D_0019CAD0, 0x59);
    }
    if (input == 0) {
        assert_fail(&D_0019CAD0, 0x5A);
    }
    if (page == 0) {
        assert_fail(&D_0019CAD0, 0x5B);
    }
    return 1;
}
