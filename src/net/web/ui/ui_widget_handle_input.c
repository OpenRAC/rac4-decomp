/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiWidget UiWidget;
typedef struct UiWidgetContext UiWidgetContext;
typedef struct UiWidgetVtable UiWidgetVtable;
struct UiWidgetContext {
    char _p0[0x4];
    s32 input;
};
struct UiWidgetVtable {
    char _p0[0x20];
    s32 (*accepts_input)();
};
struct UiWidget {
    char _p0[0x80];
    UiWidgetContext *context;
    char _p84[0x2C];
    UiWidgetVtable *vtable;
};

s32 web_input_get_action(s32, s32, s32);
s32 web_get_manager();
void web_manager_dispatch_event(s32, s32, void *);
void assert_fail(void *, s32);
extern s32 str_svtag_cpp;

/* Default input handler: if the widget accepts input, reports it to the page manager, and
   reports a second event when confirm is pressed. */
void ui_widget_handle_input(UiWidget *widget) {
    s32 manager;
    s32 input;

    input = widget->context->input;
    if (input == 0) {
        assert_fail(&str_svtag_cpp, 0xF7);
    }
    manager = web_get_manager();
    if (widget->vtable->accepts_input(widget) != 0) {
        web_manager_dispatch_event(manager, 8, widget);
        if (web_input_get_action(input, 0x11, 0x10) != 0) {
            web_manager_dispatch_event(manager, 0, widget);
        }
    }
}
