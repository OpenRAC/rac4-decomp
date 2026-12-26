/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 web_get_manager(void);
extern void web_manager_take_link(void *a, void *b);
extern s32 ui_focus_move(void *a, void *b, s32 c, s32 d, s32 e);
extern void text_area_tag_set_line_colors(void *arg0, s32 arg1);
extern void text_area_tag_move_line(void *, s8, s32);
extern void text_area_tag_cursor_left(void *a);
extern void text_area_tag_cursor_right(void *a);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_text_area_tag_cpp[];

/* Handles input on a text area: swaps a value while it has the highlight, then acts on the
   buttons (leave, scroll, move the cursor, open the keyboard). Returns non-zero unless the input
   moved to another tag. */
s32 text_area_tag_handle_input(void *tag_ptr, s32 browser) {
    u8 *s0;
    u8 *s1;
    u8 *s2;
    u8 *vt;
    s32 v;

    s0 = tag_ptr;
    if (*(s32 *)(s0 + 0x18C) == 0) {
        vt = *(u8 **)(s0 + 0xB0);
        v = (*(s32 (**)(void *))(vt + 0x20))(s0);
        if (v != 0 && *(s32 *)(s0 + 0x190) == 0) {
            *(s32 *)(s0 + 0x190) = 1;
            text_area_tag_set_line_colors(s0, *(s32 *)(s0 + 0x138));
        } else {
            vt = *(u8 **)(s0 + 0xB0);
            if ((*(s32 (**)(void *))(vt + 0x20))(s0) == 0 && *(s32 *)(s0 + 0x190) != 0) {
                *(s32 *)(s0 + 0x190) = 0;
                text_area_tag_set_line_colors(s0, *(s32 *)(s0 + 0x12C));
            }
        }
    }
    vt = *(u8 **)(s0 + 0xB0);
    if ((*(s32 (**)(void *))(vt + 0x20))(s0) == 0) {
        return 1;
    }
    s2 = (u8 *)web_get_manager();
    s1 = *(u8 **)(*(u8 **)(s0 + 0x80) + 4);
    if (*(s32 *)s0 == 0) {
        assert_fail(str_text_area_tag_cpp, 0x13C);
    }
    if (s1 == 0) {
        assert_fail(str_text_area_tag_cpp, 0x13D);
    }
    if (browser == 0) {
        assert_fail(str_text_area_tag_cpp, 0x13E);
    }
    v = web_input_get_action((s32)s1, 0x11, 4);
    if (v != 0 || (v = web_input_get_action((s32)s1, 0x11, 5)) != 0) {
        text_area_tag_move_line(s0, v, 0);
    }
    if (*(s32 *)(s2 + 0x24) == 0) {
        if (web_input_get_action((s32)s1, 0x11, 0) != 0 || web_input_get_action((s32)s1, 0x11, 1) != 0 || web_input_get_action((s32)s1, 0x11, 2) != 0 || web_input_get_action((s32)s1, 0x11, 3) != 0) {
            s2 = *(u8 **)(*(u8 **)(s0 + 0x80));
            if (s2 == 0) {
                assert_fail(str_text_area_tag_cpp, 0x155);
            }
            return ui_focus_move(s0, s1, s2, *(s32 *)s0, browser) == 0;
        }
        if (web_input_get_action((s32)s1, 0x11, 6) != 0) {
            text_area_tag_cursor_left(s0);
        }
        if (web_input_get_action((s32)s1, 0x11, 7) != 0) {
            text_area_tag_cursor_right(s0);
        }
        vt = *(u8 **)(s0 + 0xB0);
        if ((*(s32 (**)(void *))(vt + 0x2C))(s0) != 0) {
            if (web_input_get_action((s32)s1, 0x11, 0x12) != 0) {
                web_manager_take_link(s2, s0);
            }
            vt = *(u8 **)(s0 + 0xB0);
            (*(void (**)(void *, void *))(vt + 0x68))(s0, s1);
        }
    } else {
        vt = *(u8 **)(s1 + 0xD8);
        (*(void (**)(void *, void *))(vt + 0x30))(s1, s0);
    }
    return 1;
}
