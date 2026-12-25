/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void func_01EE68FC(void *, void *, s32);
extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EEE39C(void);
extern s32 func_01EF4188(void *, s32, s32, s32, void *);
extern void assert_fail(const char *, s32);
extern char D_0019D208[];
extern char D_0019D220[];

/* Handles input on a static image tag: the action button follows its href, and the four
   directions move to another tag. Returns 0 when the input was used up, else non-zero. */
s32 func_01EF8F4C(u8 *tag, u8 *browser)
{
    s32 input;
    s32 drawer;
    u8 *temp_v0;
    u8 *vt;

    input = *(s32 *)(*(u8 **)(tag + 0x80) + 4);
    if (*(s32 *)tag == 0) {
        assert_fail(D_0019D208, 0x5A);
    }
    if (input == 0) {
        assert_fail(D_0019D208, 0x5B);
    }
    if (browser == 0) {
        assert_fail(D_0019D208, 0x5C);
    }
    if (func_01EED8A4(input, 0x11, 0x10) != 0) {
        vt = *(u8 **)(tag + 0xB0);
        if ((*(s32 (**)(u8 *))(vt + 0x24))(tag) == 0) {
            vt = *(u8 **)(tag + 0xB0);
            if ((*(s32 (**)(u8 *))(vt + 0x20))(tag) != 0 && *(s32 *)(browser + 0x5B10) == 0) {
                if ((s32)tag == -0xB4) {
                    assert_fail(D_0019D208, 0x63);
                }
                if (*(s8 *)(tag + 0xB4) != 0) {
                    func_01EE68FC(browser, tag + 0xB4, 0);
                    temp_v0 = (u8 *)func_01EEE39C();
                    (*(s32 (**)(void *, s32, char *))(*(u8 **)temp_v0 + 0xC))(temp_v0, 1, D_0019D220);
                    return 0;
                }
            }
        }
    }
    vt = *(u8 **)(tag + 0xB0);
    if ((*(s32 (**)(u8 *))(vt + 0x20))(tag) != 0) {
        if (func_01EED8A4(input, 0x11, 0) != 0 || func_01EED8A4(input, 0x11, 1) != 0 || func_01EED8A4(input, 0x11, 2) != 0 || func_01EED8A4(input, 0x11, 3) != 0) {
            drawer = *(s32 *)*(u8 **)(tag + 0x80);
            if (drawer == 0) {
                assert_fail(D_0019D208, 0x77);
            }
            return func_01EF4188(tag, input, drawer, *(s32 *)tag, browser) == 0;
        }
        return 1;
    }
    return 1;
}
