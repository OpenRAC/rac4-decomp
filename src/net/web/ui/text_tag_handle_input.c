/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern void web_page_open_address(void *, s8 *, s32);
extern s32 ui_focus_move(void *, s32, s32, s32, s32);
extern void assert_fail(const char *, s32);
extern char str_text_tag_cpp[];

/* Input handler of a widget: if it accepts input, confirm follows its link when it has one, and
   a direction button moves the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 text_tag_handle_input(void *widget, void *page) {
    s32 input;
    s32 listener;
    s8 *link;
    s32 (*accepts_input)(void *);

    input = *(s32 *)((u8 *)*(void **)((u8 *)widget + 0x80) + 4);
    if (*(s32 *)widget == 0) {
        assert_fail(str_text_tag_cpp, 0x71);
    }
    if (input == 0) {
        assert_fail(str_text_tag_cpp, 0x72);
    }
    if (page == 0) {
        assert_fail(str_text_tag_cpp, 0x73);
    }
    accepts_input = *(s32 (**)(void *))((u8 *)*(void **)((u8 *)widget + 0xB0) + 0x20);
    if (accepts_input(widget) == 0) {
        return 1;
    }
    if (web_input_get_action(input, 0x11, 0x10) != 0) {
        if (*(s32 *)((u8 *)page + 0x5B10) == 0) {
            link = *(s8 **)((u8 *)widget + 0x144);
            if (link != 0 && *link != 0) {
                web_page_open_address(page, link, *(s32 *)((u8 *)widget + 0x148));
                return 0;
            }
        }
    }
    if (web_input_get_action(input, 0x11, 0) != 0 || web_input_get_action(input, 0x11, 1) != 0 ||
        web_input_get_action(input, 0x11, 2) != 0 || web_input_get_action(input, 0x11, 3) != 0) {
        listener = *(s32 *)*(void **)((u8 *)widget + 0x80);
        if (listener == 0) {
            assert_fail(str_text_tag_cpp, 0x8B);
        }
        return ui_focus_move(widget, input, listener, *(s32 *)widget, (s32)page) == 0;
    }
    return 1;
}
