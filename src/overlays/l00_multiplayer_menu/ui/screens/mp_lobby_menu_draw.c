#include "common.h"
#include "names/levels.h"

// Call `mp_screen_tick`, then method +0x1C of the object at +0x2A8 when there is one.

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    char _p0[0x1C];
    void (*f1C)(Widget *arg0);
} WidgetVtbl;

struct Widget {
    char _p0[0x58];
    WidgetVtbl *vtable;
};

typedef struct LobbyScreen {
    char _p0[0x2A8];
    Widget *keyboard;
} LobbyScreen;

extern void mp_screen_tick(LobbyScreen *arg0);

/* Runs the base menu page routine `mp_screen_tick`, then calls method +0x1C of the widget at
   +0x2A8 when there is one. */
void mp_lobby_menu_draw(LobbyScreen *page) {
    Widget *widget;

    mp_screen_tick(page);
    widget = page->keyboard;
    if (widget != 0) {
        widget->vtable->f1C(widget);
    }
}
