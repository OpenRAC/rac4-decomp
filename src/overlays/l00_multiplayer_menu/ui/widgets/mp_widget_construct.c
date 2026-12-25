#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x58];
    void *f58;
};

void mp_widget_init(void *);
extern s32 mp_widget_vtable[];

/* Sets the base widget vtable and initializes the widget from the descriptor; returns the
   widget. */
void *mp_widget_construct(Type1 *widget) {
    widget->f58 = mp_widget_vtable;
    mp_widget_init(widget);
    return widget;
}
