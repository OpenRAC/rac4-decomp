/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type2 Type2;
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8[6];
    s32 (*f20)(void *);
};
typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s8 pad4[0x7C];
    Type2 *f80;
    s8 pad84[0x2C];
    Type2 *fB0;
    s8 padB4[0xD8];
    s32 f18C;
};
extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EF4188();
extern void form_tag_toggle_checkbox(s32, void *);
extern void assert_fail(const char *, s32);
extern char D_0019D938[];

/* Handles input on a checkbox: the action button toggles it through its form, and the directions
   move to another tag. Returns 1 unless the input moved away. */
s32 func_01EFE120(Type1 *tag, s32 browser) {
    s32 input;
    s32 drawer;

    input = tag->f80->f4;
    if (tag->f0 == 0) {
        assert_fail(D_0019D938, 0x7B);
    }
    if (input == 0) {
        assert_fail(D_0019D938, 0x7C);
    }
    if (browser == 0) {
        assert_fail(D_0019D938, 0x7D);
    }
    if (tag->fB0->f20(tag) != 0) {
        if (func_01EED8A4(input, 0x11, 0x10) != 0) {
            if (tag->f18C == 0) {
                assert_fail(D_0019D938, 0x83);
            }
            form_tag_toggle_checkbox(tag->f18C, tag);
        }
        if (func_01EED8A4(input, 0x11, 0) != 0 || func_01EED8A4(input, 0x11, 1) != 0 || func_01EED8A4(input, 0x11, 2) != 0 || func_01EED8A4(input, 0x11, 3) != 0) {
            drawer = tag->f80->f0;
            if (drawer == 0) {
                assert_fail(D_0019D938, 0x8D);
            }
            return func_01EF4188(tag, input, drawer, tag->f0, browser) == 0;
        }
        return 1;
    }
    return 1;
}
