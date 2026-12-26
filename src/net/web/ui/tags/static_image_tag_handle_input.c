/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_page_open_address(void *, void *, s32);
extern u32 web_input_get_action(s32, s32, s32);
extern s32 func_01EEE39C(void);
extern s32 ui_focus_move(void *, s32, s32, s32, void *);
extern void assert_fail(const char *, s32);
extern char str_static_image_tag_cpp[];
extern char static_image_empty_argument[];

/* Handles input on a static image tag: the action button follows its href, and the four
   directions move to another tag. Returns 0 when the input was used up, else non-zero. */
s32 static_image_tag_handle_input(u8 *tag, u8 *browser)
{
    s32 input;
    s32 drawer;
    u8 *temp_v0;
    u8 *vt;

    input = *(s32 *)(*(u8 **)(tag + 0x80) + 4);
    if (*(s32 *)tag == 0) {
        assert_fail(str_static_image_tag_cpp, 0x5A);
    }
    if (input == 0) {
        assert_fail(str_static_image_tag_cpp, 0x5B);
    }
    if (browser == 0) {
        assert_fail(str_static_image_tag_cpp, 0x5C);
    }
    if (web_input_get_action(input, 0x11, 0x10) != 0) {
        vt = *(u8 **)(tag + 0xB0);
        if ((*(s32 (**)(u8 *))(vt + 0x24))(tag) == 0) {
            vt = *(u8 **)(tag + 0xB0);
            if ((*(s32 (**)(u8 *))(vt + 0x20))(tag) != 0 && *(s32 *)(browser + 0x5B10) == 0) {
                if ((s32)tag == -0xB4) {
                    assert_fail(str_static_image_tag_cpp, 0x63);
                }
                if (*(s8 *)(tag + 0xB4) != 0) {
                    web_page_open_address(browser, tag + 0xB4, 0);
                    temp_v0 = (u8 *)func_01EEE39C();
                    (*(s32 (**)(void *, s32, char *))(*(u8 **)temp_v0 + 0xC))(temp_v0, 1, static_image_empty_argument);
                    return 0;
                }
            }
        }
    }
    vt = *(u8 **)(tag + 0xB0);
    if ((*(s32 (**)(u8 *))(vt + 0x20))(tag) != 0) {
        if (web_input_get_action(input, 0x11, 0) != 0 || web_input_get_action(input, 0x11, 1) != 0 || web_input_get_action(input, 0x11, 2) != 0 || web_input_get_action(input, 0x11, 3) != 0) {
            drawer = *(s32 *)*(u8 **)(tag + 0x80);
            if (drawer == 0) {
                assert_fail(str_static_image_tag_cpp, 0x77);
            }
            return ui_focus_move(tag, input, drawer, *(s32 *)tag, browser) == 0;
        }
        return 1;
    }
    return 1;
}
