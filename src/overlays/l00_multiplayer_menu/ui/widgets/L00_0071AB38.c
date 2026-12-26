#include "common.h"

// Call method +0xE8 of the object at +0xB0.

typedef struct MpWidget MpWidget;

typedef struct Type2 {
    char _p0[0xE8];
    void (*fE8)(MpWidget *arg0);
} Type2;

struct MpWidget {
    char _p0[0x58];
    Type2 *vtable;
};

typedef struct Type1 {
    char _p0[0xB0];
    MpWidget *prompt_widget;
} Type1;

/* Calls method +0xE8 of the widget at +0xB0. */
void func_L00_0071AB38(Type1 *screen) {
    MpWidget *widget = screen->prompt_widget;

    widget->vtable->fE8(widget);
}
