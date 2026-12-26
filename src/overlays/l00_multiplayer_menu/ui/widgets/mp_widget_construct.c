#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
struct MpWidget {
    char _p0[0x58];
    void *vtable;
};

void mp_widget_init(void *);
extern s32 mp_widget_vtable[];

/* Sets the base widget vtable and initializes the widget from the descriptor; returns the
   widget. */
void *mp_widget_construct(MpWidget *widget) {
    widget->vtable = mp_widget_vtable;
    mp_widget_init(widget);
    return widget;
}
