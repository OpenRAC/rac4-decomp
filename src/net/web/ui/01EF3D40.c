/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
struct Type2 {
    char _p0[0x4];
    s32 f4;
};
struct Type3 {
    char _p0[0x20];
    s32 (*f20)();
};
struct Type1 {
    char _p0[0x80];
    Type2 *f80;
    char _p84[0x2C];
    Type3 *fB0;
};

s32 func_01EED8A4(s32, s32, s32);
s32 func_01EEE12C();
void func_01EEF814(s32, s32, void *);
void assert_fail(void *, s32);
extern s32 D_0019C7B8;

/* Default input handler: if the widget accepts input, reports it to the page manager, and
   reports a second event when confirm is pressed. */
void func_01EF3D40(Type1 *widget) {
    s32 manager;
    s32 input;

    input = widget->f80->f4;
    if (input == 0) {
        assert_fail(&D_0019C7B8, 0xF7);
    }
    manager = func_01EEE12C();
    if (widget->fB0->f20(widget) != 0) {
        func_01EEF814(manager, 8, widget);
        if (func_01EED8A4(input, 0x11, 0x10) != 0) {
            func_01EEF814(manager, 0, widget);
        }
    }
}
