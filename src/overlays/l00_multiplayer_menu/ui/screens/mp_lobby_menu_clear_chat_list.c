#include "common.h"
#include "names/levels.h"

// Call methods +0x7C and +0xA0 (with 1) of the object at +0xD4.

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    char _p0[0x7C];
    void (*f7C)(Widget *arg0);
    char _p80[0xA0 - 0x80];
    void (*fA0)(Widget *arg0, s32 arg1);
} WidgetVtbl;

struct Widget {
    char _p0[0x58];
    WidgetVtbl *vtable;
};

typedef struct LobbyScreen {
    char _p0[0xD4];
    Widget *fD4;
} LobbyScreen;

/* Calls methods +0x7C and +0xA0 (with 1) of the widget at +0xD4. */
void mp_lobby_menu_clear_chat_list(LobbyScreen *page) {
    page->fD4->vtable->f7C(page->fD4);
    page->fD4->vtable->fA0(page->fD4, 1);
}
