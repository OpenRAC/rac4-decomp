/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 func_01EEE39C(void);
extern s32 ui_focus_move(void *, s32, s32, s32, void *);
extern void form_tag_submit(void *, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_submit_input_tag_cpp[];
extern char submit_input_empty_argument[];

typedef struct {
    s32 renderer;
    s32 input;
} UiWidgetContext;

typedef struct {
    u8 pad0[0x20];
    s32 (*accepts_input)(void *);
} UiWidgetVtable;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(void *, s32, void *);
} Vt2;

typedef struct {
    s32 element;
    u8 pad4[0x7C];
    UiWidgetContext *context;
    u8 pad84[0x2C];
    UiWidgetVtable *vtable;
    u8 padB4[0xA0];
    void *form;
} SubmitInputTag;

// Checks the object's state and hands its handler and flags to `ui_focus_move`, returning 1 when nothing is to be done.
s32 submit_input_tag_handle_input(SubmitInputTag *widget, s32 context) {
    s32 s1;
    s32 s2;
    Vt2 **o;
    void **t;

    s1 = widget->context->input;
    if (widget->element == 0) {
        assert_fail((char *)str_submit_input_tag_cpp, 0x5D);
    }
    if (s1 == 0) {
        assert_fail((char *)str_submit_input_tag_cpp, 0x5E);
    }
    if (context == 0) {
        assert_fail((char *)str_submit_input_tag_cpp, 0x5F);
    }
    t = (void **)widget->vtable;
    t = (void **)t[8];
    if (((s32 (*)(SubmitInputTag *))t)(widget) == 0) {
        return 1;
    }
    if (web_input_get_action(s1, 0x11, 0x10) != 0) {
        if (*(u32 *)((u8 *)widget + 0x154) == 0) {
            assert_fail((char *)str_submit_input_tag_cpp, 0x65);
        }
        form_tag_submit(widget->form, context);
        o = (Vt2 **)func_01EEE39C();
        (*o)->fC(o, 1, submit_input_empty_argument);
    }
    if (web_input_get_action(s1, 0x11, 0) != 0 || web_input_get_action(s1, 0x11, 1) != 0 || web_input_get_action(s1, 0x11, 2) != 0
        || web_input_get_action(s1, 0x11, 3) != 0) {
        s2 = widget->context->renderer;
        if (s2 == 0) {
            assert_fail((char *)str_submit_input_tag_cpp, 0x71);
        }
        return ui_focus_move(widget, s1, s2, widget->element, (void *)context) == 0;
    }
    return 1;
}
