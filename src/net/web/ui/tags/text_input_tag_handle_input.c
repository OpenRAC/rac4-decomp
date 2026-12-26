/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 web_get_manager(void);
extern void web_manager_take_link(void *, void *);
extern s32 ui_focus_move(void *, void *, s32, s32, s32);
extern void assert_fail(char *, s32);
extern char str_text_input_tag_cpp[];

/* Handles input on a text input tag: the directions move to another tag, and the action button
   calls its activate method. Returns 1 unless the input moved away. */
s32 text_input_tag_handle_input(s32 *tag, s32 browser) {
    s32 *input;
    s32 *temp_v0;
    s32 drawer;

    input = (s32 *)((s32 *)tag[0x20])[1];
    if (tag[0] == 0) {
        assert_fail(str_text_input_tag_cpp, 0xE2);
    }
    if (input == NULL) {
        assert_fail(str_text_input_tag_cpp, 0xE3);
    }
    if (browser == 0) {
        assert_fail(str_text_input_tag_cpp, 0xE4);
    }
    if (((s32 (*)(void *))((s32 *)tag[0x2C])[8])(tag) == 0) {
        return 1;
    }
    temp_v0 = (s32 *)web_get_manager();
    if (temp_v0[9] == 0) {
        if (web_input_get_action((s32)input, 0x11, 0) != 0 || web_input_get_action((s32)input, 0x11, 1) != 0 ||
            web_input_get_action((s32)input, 0x11, 2) != 0 || web_input_get_action((s32)input, 0x11, 3) != 0) {
            drawer = ((s32 *)tag[0x20])[0];
            if (drawer == 0) {
                assert_fail(str_text_input_tag_cpp, 0xF2);
            }
            return ui_focus_move(tag, input, drawer, tag[0], browser) == 0;
        }
        if (web_input_get_action((s32)input, 0x11, 0x12) != 0) {
            if (((s32 (*)(void *))((s32 *)tag[0x2C])[0xB])(tag) != 0) {
                web_manager_take_link(temp_v0, tag);
            }
        }
        if (((s32 (*)(void *))((s32 *)tag[0x2C])[0xB])(tag) != 0) {
            ((void (*)(void *, void *))((s32 *)tag[0x2C])[0x1A])(tag, input);
            return 1;
        }
    } else if (((s32 (*)(void *))((s32 *)tag[0x2C])[0xB])(tag) != 0) {
        ((void (*)(void *, void *))((s32 *)input[0x36])[0xC])(input, tag);
    }
    return 1;
}
