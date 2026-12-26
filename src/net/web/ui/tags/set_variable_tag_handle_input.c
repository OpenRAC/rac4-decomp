/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SetVariableTag SetVariableTag;
typedef struct UiWidgetContext UiWidgetContext;
struct UiWidgetContext {
    char _p0[0x4];
    s32 input;
};
struct SetVariableTag {
    s32 element;
    char _p4[0x7C];
    UiWidgetContext *context;
    char _p84[0x30];
    s32 refresh_delay;
};

s32 web_page_set_refresh_delay(s32, s32);
s32 assert_fail(void *, s32);
extern s32 str_set_variable_tag_cpp[];

/* Asserts that the widget, its input and the page are set, then passes a positive value of the
   word at 0xB4 to `web_page_set_refresh_delay` and returns 1. */
s32 set_variable_tag_handle_input(SetVariableTag *widget, s32 page) {
    s32 input;
    s32 value;

    input = widget->context->input;
    if (widget->element == 0) {
        assert_fail(str_set_variable_tag_cpp, 0x5D);
    }
    if (input == 0) {
        assert_fail(str_set_variable_tag_cpp, 0x5E);
    }
    if (page == 0) {
        assert_fail(str_set_variable_tag_cpp, 0x5F);
    }
    value = widget->refresh_delay;
    if (value > 0) {
        web_page_set_refresh_delay(page, value);
    }
    return 1;
}
