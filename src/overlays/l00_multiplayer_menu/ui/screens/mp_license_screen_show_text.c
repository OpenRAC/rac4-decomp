#include "common.h"
#include "names/levels.h"

// Call method +0xF0 of the object at +0xB8 with +0x260.

typedef struct Widget Widget;

typedef struct WidgetVtable {
    char _p0[0xF0];
    void (*fF0)(Widget *arg0, s32 arg1);
} WidgetVtable;

struct Widget {
    char _p0[0x58];
    WidgetVtable *vtable;
};

typedef struct MpLicenseScreen {
    char _p0[0xB8];
    Widget *fB8;
    char _pBC[0x260 - 0xBC];
    s32 f260;
} MpLicenseScreen;

/* Passes the value at +0x260 of the screen to the method at 0xF0 of its item at +0xB8. */
void mp_license_screen_show_text(MpLicenseScreen *menu) {
    Widget *item = menu->fB8;

    item->vtable->fF0(item, menu->f260);
}
