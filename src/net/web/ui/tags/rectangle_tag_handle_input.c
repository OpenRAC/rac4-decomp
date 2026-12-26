/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RectangleTag RectangleTag;
typedef struct UiWidgetContext UiWidgetContext;
struct UiWidgetContext {
    char _p0[0x4];
    s32 input;
};
struct RectangleTag {
    s32 element;
    char _p4[0x7C];
    UiWidgetContext *context;
};

void assert_fail(void *, s32);
extern s32 str_rectangle_tag_cpp;

/* Asserts that the widget, its input and the argument are set, then returns 1. */
s32 rectangle_tag_handle_input(RectangleTag *widget, s32 page) {
    s32 input;

    input = widget->context->input;
    if (widget->element == 0) {
        assert_fail(&str_rectangle_tag_cpp, 0x59);
    }
    if (input == 0) {
        assert_fail(&str_rectangle_tag_cpp, 0x5A);
    }
    if (page == 0) {
        assert_fail(&str_rectangle_tag_cpp, 0x5B);
    }
    return 1;
}
