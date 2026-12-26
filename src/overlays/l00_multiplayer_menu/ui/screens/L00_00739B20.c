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

typedef struct PlayerPickerMenu {
    char _p0[0xB0];
    Widget *fB0;
} PlayerPickerMenu;

/* Calls the method at +0xE8 on the screen's first widget. */
void func_L00_00739B20(PlayerPickerMenu *menu) {
    Widget *widget = menu->fB0;

    widget->vtable->set_text(widget);
}
