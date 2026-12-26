/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct UiWidget UiWidget;
typedef struct UiWidgetVtable UiWidgetVtable;
struct UiWidgetVtable {
    char _p0[0x28];
    s32 (*accepts_focus)();
};
struct UiWidget {
    char _p0[0x8];
    s32 focused;
    char _pC[0x9C];
    s32 disabled;
    char _pAC[0x4];
    UiWidgetVtable *vtable;
};

/* Sets the widget's focus flag, which stays 0 unless the widget accepts input and is not
   blocked. */
void ui_widget_set_focus(UiWidget *widget, s32 focused) {
    s32 value;

    value = 0;
    if (widget->vtable->accepts_focus() != 0) {
        value = (widget->disabled == 0) ? (focused != 0) : 0;
    }
    widget->focused = value;
}
