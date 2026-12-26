#include "common.h"
#include "names/levels.h"

// Call `mp_screen_tick`, then method +0x1C of the object at +0x268.

typedef struct Widget Widget;

typedef struct WidgetMethods {
    char _p0[0x1C];
    void (*update)(Widget *arg0);
} WidgetMethods;

struct Widget {
    char _p0[0x58];
    WidgetMethods *vtable;
};

typedef struct ChatScreen {
    char _p0[0x2870];
    Widget *text_entry;
} ChatScreen;

extern void mp_screen_tick(ChatScreen *arg0);

/* Runs the base screen step and then the +0x1C method of the text entry widget, probably to draw
   it. */
void mp_chat_screen_draw(ChatScreen *screen) {
    Widget *o;

    mp_screen_tick(screen);
    o = screen->text_entry;
    o->vtable->update(o);
}
