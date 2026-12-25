/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EEE39C(void);
extern void assert_fail(const char *, s32);
extern void func_01EE68FC(void *, s8 *, s32);
extern s32 func_01EF4188(void *, s32, s32, s32, void *);
extern char D_0019C9F0[];
extern char D_0019CA00[];

typedef s32 (*VtFn)(void *);
typedef void (*VtFnArgs)(void *, s32, void *);

/* Input handler of a widget with a link: confirm follows the link with a page event, a direction
   button moves the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 func_01EF5C54(u8 *widget, u8 *page)
{
    s32 input;
    s32 listener;
    s8 *link;
    void **temp_v0;
    void **temp_v0_2;
    void **vt;

    input = *(s32 *)(*(u8 **)(widget + 0x80) + 4);
    if (*(s32 *)widget == 0) {
        assert_fail(D_0019C9F0, 0xA2);
    }
    if (input == 0) {
        assert_fail(D_0019C9F0, 0xA3);
    }
    if (page == NULL) {
        assert_fail(D_0019C9F0, 0xA4);
    }
    vt = *(void ***)(widget + 0xB0);
    if (((VtFn)(vt[8]))(widget) != 0) {
        if (func_01EED8A4(input, 0x11, 0x10) != 0) {
            vt = *(void ***)(widget + 0xB0);
            if (((VtFn)(vt[9]))(widget) == 0) {
                if (*(s32 *)(page + 0x5B10) == 0) {
                    link = *(s8 **)(widget + 0xC0);
                    if ((link != NULL) && (*link != 0)) {
                        func_01EE68FC(page, link, *(s32 *)(widget + 0xC8));
                        temp_v0 = (void **)func_01EEE39C();
                        ((VtFnArgs)((*(void ***)temp_v0)[3]))(temp_v0, 1, D_0019CA00);
                        return 0;
                    }
                }
                temp_v0_2 = (void **)func_01EEE39C();
                ((VtFnArgs)((*(void ***)temp_v0_2)[3]))(temp_v0_2, 6, D_0019CA00);
            }
        }
        if ((func_01EED8A4(input, 0x11, 0) != 0) || (func_01EED8A4(input, 0x11, 1) != 0) || (func_01EED8A4(input, 0x11, 2) != 0) || (func_01EED8A4(input, 0x11, 3) != 0)) {
            listener = *(s32 *)(*(u8 **)(widget + 0x80));
            if (listener == 0) {
                assert_fail(D_0019C9F0, 0xCE);
            }
            return func_01EF4188(widget, input, listener, *(s32 *)widget, page) == 0;
        }
        return 1;
    }
    return 1;
}
