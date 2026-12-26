#include "common.h"

// Call method +0xE8 of the object at +0xB0.

typedef struct Widget Widget;

typedef struct WidgetMethods {
    char _p0[0xE8];
    void (*set_text)(Widget *arg0);
} WidgetMethods;

struct Widget {
    char _p0[0x58];
    WidgetMethods *vtable;
};

typedef struct ButtonPromptScreen {
    char _p0[0xB4];
    Widget *fB0;
} ButtonPromptScreen;

/* Calls the +0xE8 method of the widget in slot 1 (+0xB4). */
void func_L00_0072A150(ButtonPromptScreen *arg0) {
    Widget *o = arg0->fB0;

    o->vtable->set_text(o);
}
