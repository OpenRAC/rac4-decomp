/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 func_01EEE39C(void);
extern void assert_fail(const char *, s32);
extern void web_page_open_address(void *, s8 *, s32);
extern s32 ui_focus_move(void *, s32, s32, s32, void *);
extern char str_button_tag_cpp[];
extern char button_tag_empty_argument[];

typedef s32 (*VtFn)(void *);
typedef void (*VtFnArgs)(void *, s32, void *);

/* Input handler of a widget with a link: confirm follows the link with a page event, a direction
   button moves the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 button_tag_handle_input(u8 *widget, u8 *page)
{
    s32 input;
    s32 listener;
    s8 *link;
    void **temp_v0;
    void **temp_v0_2;
    void **vt;

    input = *(s32 *)(*(u8 **)(widget + 0x80) + 4);
    if (*(s32 *)widget == 0) {
        assert_fail(str_button_tag_cpp, 0xA2);
    }
    if (input == 0) {
        assert_fail(str_button_tag_cpp, 0xA3);
    }
    if (page == NULL) {
        assert_fail(str_button_tag_cpp, 0xA4);
    }
    vt = *(void ***)(widget + 0xB0);
    if (((VtFn)(vt[8]))(widget) != 0) {
        if (web_input_get_action(input, 0x11, 0x10) != 0) {
            vt = *(void ***)(widget + 0xB0);
            if (((VtFn)(vt[9]))(widget) == 0) {
                if (*(s32 *)(page + 0x5B10) == 0) {
                    link = *(s8 **)(widget + 0xC0);
                    if ((link != NULL) && (*link != 0)) {
                        web_page_open_address(page, link, *(s32 *)(widget + 0xC8));
                        temp_v0 = (void **)func_01EEE39C();
                        ((VtFnArgs)((*(void ***)temp_v0)[3]))(temp_v0, 1, button_tag_empty_argument);
                        return 0;
                    }
                }
                temp_v0_2 = (void **)func_01EEE39C();
                ((VtFnArgs)((*(void ***)temp_v0_2)[3]))(temp_v0_2, 6, button_tag_empty_argument);
            }
        }
        if ((web_input_get_action(input, 0x11, 0) != 0) || (web_input_get_action(input, 0x11, 1) != 0) || (web_input_get_action(input, 0x11, 2) != 0) || (web_input_get_action(input, 0x11, 3) != 0)) {
            listener = *(s32 *)(*(u8 **)(widget + 0x80));
            if (listener == 0) {
                assert_fail(str_button_tag_cpp, 0xCE);
            }
            return ui_focus_move(widget, input, listener, *(s32 *)widget, page) == 0;
        }
        return 1;
    }
    return 1;
}
