/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
typedef struct MpWidgetVtable MpWidgetVtable;
struct MpWidgetVtable {
    char _p0[0x20];
    s32 (*f20)();
};
struct MpWidget {
    char _p0[0x4];
    s32 state;
    char _p8[0x50];
    MpWidgetVtable *vtable;
};

/* Calls the widget's vtable method at +0x20 when the new state is below 4, or when the old state
   is below 4; returns the old state. */
s32 mp_widget_state_notify(MpWidget *widget, s32 new_state) {
    s32 temp_s0;

    temp_s0 = widget->state;
    if (((temp_s0 < 4) && (new_state >= 4)) || (new_state < 4)) {
        widget->vtable->f20();
    }
    return temp_s0;
}
