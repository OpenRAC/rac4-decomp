/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern void func_01EE68FC(void *, s8 *, s32);
extern s32 func_01EF4188(void *, s32, s32, s32, s32);
extern void assert_fail(const char *, s32);
extern char D_0019C670[];

/* Input handler of a widget: if it accepts input, confirm follows its link when it has one, and
   a direction button moves the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 func_01EF28AC(void *widget, void *page) {
    s32 input;
    s32 listener;
    s8 *link;
    s32 (*accepts_input)(void *);

    input = *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x80) + 4);
    if (*(s32 *)widget == 0) {
        assert_fail(D_0019C670, 0x71);
    }
    if (input == 0) {
        assert_fail(D_0019C670, 0x72);
    }
    if (page == 0) {
        assert_fail(D_0019C670, 0x73);
    }
    accepts_input = *(s32 (**)(void *))((u8 *)*(void **)((u8 *)widget + 0xB0) + 0x20);
    if (accepts_input(widget) == 0) {
        return 1;
    }
    if (func_01EED8A4(input, 0x11, 0x10) != 0) {
        if (*(s32 *)((u8 *)page + 0x5B10) == 0) {
            link = *(s8 **)((u8 *)widget + 0x144);
            if (link != 0 && *link != 0) {
                func_01EE68FC(page, link, *(s32 *)((u8 *)widget + 0x148));
                return 0;
            }
        }
    }
    if (func_01EED8A4(input, 0x11, 0) != 0 || func_01EED8A4(input, 0x11, 1) != 0 ||
        func_01EED8A4(input, 0x11, 2) != 0 || func_01EED8A4(input, 0x11, 3) != 0) {
        listener = *(s32 *)*(void **)((u8 *)widget + 0x80);
        if (listener == 0) {
            assert_fail(D_0019C670, 0x8B);
        }
        return func_01EF4188(widget, input, listener, *(s32 *)widget, (s32)page) == 0;
    }
    return 1;
}
