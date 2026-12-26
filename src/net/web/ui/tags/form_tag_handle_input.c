/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FormTag FormTag;
typedef struct UiWidgetContext UiWidgetContext;
struct UiWidgetContext {
    char _p0[0x4];
    s32 input;
};
struct FormTag {
    s32 element;
    char _p4[0x7C];
    UiWidgetContext *context;
};

void assert_fail(void *, s32);
extern s32 str_form_tag_cpp;

/* Input handler of a form: only checks its arguments and returns 1. */
s32 form_tag_handle_input(FormTag *form, s32 browser) {
    s32 input;

    input = form->context->input;
    if (form->element == 0) {
        assert_fail(&str_form_tag_cpp, 0xA4);
    }
    if (input == 0) {
        assert_fail(&str_form_tag_cpp, 0xA5);
    }
    if (browser == 0) {
        assert_fail(&str_form_tag_cpp, 0xA6);
    }
    return 1;
}
