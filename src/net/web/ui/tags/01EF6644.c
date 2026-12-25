/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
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
    char _p84[0x30];
    s32 fB4;
};

s32 func_01EE94B4(s32, s32);
s32 assert_fail(void *, s32);
extern s32 D_0019CB38[];

/* Asserts that the widget, its input and the page are set, then passes a positive value of the
   word at 0xB4 to func_01EE94B4 and returns 1. */
s32 func_01EF6644(Type1 *widget, s32 page) {
    s32 input;
    s32 value;

    input = widget->f80->f4;
    if (widget->f0 == 0) {
        assert_fail(D_0019CB38, 0x5D);
    }
    if (input == 0) {
        assert_fail(D_0019CB38, 0x5E);
    }
    if (page == 0) {
        assert_fail(D_0019CB38, 0x5F);
    }
    value = widget->fB4;
    if (value > 0) {
        func_01EE94B4(page, value);
    }
    return 1;
}
