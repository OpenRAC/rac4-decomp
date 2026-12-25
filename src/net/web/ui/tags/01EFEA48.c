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
extern s32 D_0019D9E8;

/* Input handler of a form: only checks its arguments and returns 1. */
s32 func_01EFEA48(Type1 *form, s32 browser) {
    s32 input;

    input = form->f80->f4;
    if (form->f0 == 0) {
        assert_fail(&D_0019D9E8, 0xA4);
    }
    if (input == 0) {
        assert_fail(&D_0019D9E8, 0xA5);
    }
    if (browser == 0) {
        assert_fail(&D_0019D9E8, 0xA6);
    }
    return 1;
}
