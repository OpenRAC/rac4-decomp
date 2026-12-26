#include "common.h"
#include "names/levels.h"

typedef struct MpWidgetVtable {
    u8 pad0[0x18];
    s32 (*handle_input)(void *, s32);
} MpWidgetVtable;

typedef struct MpWidget {
    u8 pad0[0x58];
    MpWidgetVtable *vtable;
} MpWidget;

typedef struct MpScreen {
    u8 pad0[0xB0];
    MpWidget *widgets[0x60];
    s32 selected_widget;
} MpScreen;

extern s32 mp_screen_validate_selection(void *arg0);

/* Calls method 0x18 of the object in the slot selected by field 0x230, returning 1 when it reports 1, otherwise 0. */
s32 mp_screen_input_selected_widget(MpScreen *arg0, s32 arg1) {
    mp_screen_validate_selection(arg0);
    if (arg0->selected_widget >= 0) {
        switch (arg0->widgets[arg0->selected_widget]->vtable->handle_input(arg0->widgets[arg0->selected_widget], arg1)) {
        case 1:
            return 1;
        }
    }
    return 0;
}
