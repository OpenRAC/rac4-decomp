#include "common.h"
#include "names/levels.h"

// Call `mp_screen_tick`, then method +0x1C of the object at +0x268.

typedef struct MpKeyboard MpKeyboard;

typedef struct MpWidgetVtable {
    char _p0[0x1C];
    void (*update)(MpKeyboard *arg0);
} MpWidgetVtable;

struct MpKeyboard {
    char _p0[0x58];
    MpWidgetVtable *vtable;
};

typedef struct MpTextEntryScreen {
    char _p0[0x268];
    MpKeyboard *keyboard;
} MpTextEntryScreen;

extern void mp_screen_tick(MpTextEntryScreen *arg0);

/* Runs the base screen update and then the keyboard widget's update. */
void mp_text_entry_screen_draw(MpTextEntryScreen *screen) {
    MpKeyboard *keyboard;

    mp_screen_tick(screen);
    keyboard = screen->keyboard;
    keyboard->vtable->update(keyboard);
}
