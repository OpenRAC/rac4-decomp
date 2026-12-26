#include "common.h"
#include "names/levels.h"

typedef struct { s32 f0; s32 state; } MpWidget;
typedef struct {
    u8 _p0[0xAC];
    s32 widget_count;
    MpWidget *widgets[0x60];
    s32 selected_widget;
} MpScreen;

/* Walks the ring of fAC entries at fB0 backwards from IDX (f230 when IDX is -1, then 0); returns the first slot whose f4 is 4 or more, else -1. */
s32 mp_screen_previous_selectable(MpScreen *obj, s32 idx) {
    s32 found = -1;
    s32 i;
    s32 j;
    s32 k;

    if (idx == -1) {
        idx = obj->selected_widget;
    }
    if (idx == -1) {
        idx = 0;
    }
    for (i = 0; i < obj->widget_count; i++) {
        j = i + 1;
        k = (idx - j + obj->widget_count) % obj->widget_count;
        if (obj->widgets[k]->state >= 4) {
            found = k;
            break;
        }
    }
    return found;
}
