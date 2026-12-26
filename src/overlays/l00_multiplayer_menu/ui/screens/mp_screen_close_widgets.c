#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
typedef struct MpWidgetVtable {
    char _p0[0x14];
    void (*f14)(MpWidget *);
    char _p18[8];
    void (*set_state)(MpWidget *, s32, s32);
} MpWidgetVtable;
struct MpWidget {
    char _p0[4];
    s32 state;
    char _p8[0x58 - 8];
    MpWidgetVtable *vtable;
};
typedef struct MpScreen {
    char _p0[0xAC];
    s32 widget_count;
    MpWidget *widgets[1];
    char _pB4[0x230 - 0xB4];
    s32 selected_widget;
} MpScreen;
typedef struct {
    s32 f0;
    void *f4;
} Manager;
extern Manager gui_manager_level[];
extern void disc_read_wait(s32 repeat);
extern void func_L00_00698B08();
extern Manager *func_L00_00698D80();
extern s32 mp_screen_validate_selection(MpScreen *arg0);

// Updates the menu's widgets and then the manager.
void mp_screen_close_widgets(MpScreen *arg0) {
    s32 i;
    Manager *m;

    if (arg0->selected_widget >= 0) {
        if (arg0->widgets[arg0->selected_widget]->state >= 5) {
            arg0->widgets[arg0->selected_widget]->vtable->set_state(arg0->widgets[arg0->selected_widget], 4, 0);
        }
    }
    mp_screen_validate_selection(arg0);
    for (i = 0; i < arg0->widget_count; i++) {
        arg0->widgets[i]->vtable->f14(arg0->widgets[i]);
    }
    disc_read_wait(0);
    m = gui_manager_level;
    if (m->f4 == 0) {
        m = func_L00_00698D80();
    }
    func_L00_00698B08(m);
}
