/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type2 Type2;
struct Type2 {
    s32 renderer;
    s32 input;
    s32 f8[6];
    s32 (*accepts_input)(void *);
};
typedef struct RadioInputTag RadioInputTag;
struct RadioInputTag {
    s32 element;
    s8 pad4[0x7C];
    Type2 *context;
    s8 pad84[0x2C];
    Type2 *vtable;
    s8 padB4[0xD8];
    s32 form;
};
extern u32 web_input_get_action(s32, s32, s32);
extern s32 ui_focus_move();
extern void form_tag_select_radio(s32, void *);
extern void assert_fail(const char *, s32);
extern char str_radio_input_tag_cpp[];

/* Handles input on a radio input: the action button selects it in its form, and the directions
   move to another tag. Returns 1 unless the input moved away. */
s32 radio_input_tag_handle_input(RadioInputTag *tag, s32 browser) {
    s32 input;
    s32 drawer;

    input = tag->context->input;
    if (tag->element == 0) {
        assert_fail(str_radio_input_tag_cpp, 0x79);
    }
    if (input == 0) {
        assert_fail(str_radio_input_tag_cpp, 0x7A);
    }
    if (browser == 0) {
        assert_fail(str_radio_input_tag_cpp, 0x7B);
    }
    if (tag->vtable->accepts_input(tag) != 0) {
        if (web_input_get_action(input, 0x11, 0x10) != 0) {
            if (tag->form == 0) {
                assert_fail(str_radio_input_tag_cpp, 0x81);
            }
            form_tag_select_radio(tag->form, tag);
        }
        if (web_input_get_action(input, 0x11, 0) != 0 || web_input_get_action(input, 0x11, 1) != 0 || web_input_get_action(input, 0x11, 2) != 0 || web_input_get_action(input, 0x11, 3) != 0) {
            drawer = tag->context->renderer;
            if (drawer == 0) {
                assert_fail(str_radio_input_tag_cpp, 0x8B);
            }
            return ui_focus_move(tag, input, drawer, tag->element, browser) == 0;
        }
        return 1;
    }
    return 1;
}
