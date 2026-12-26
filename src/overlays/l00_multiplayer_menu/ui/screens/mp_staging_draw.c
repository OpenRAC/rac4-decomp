#include "common.h"
#include "names/levels.h"

// Call `mp_screen_tick`, then method +0x1C of the object at +0x268.

typedef struct MpTextEntry MpTextEntry;

typedef struct MenuWidgetVtable {
    char _p0[0x1C];
    void (*draw)(MpTextEntry *arg0);
} MenuWidgetVtable;

struct MpTextEntry {
    char _p0[0x58];
    MenuWidgetVtable *vt;
};

typedef struct MpStagingScreen {
    char _p0[0x740];
    MpTextEntry *text_entry;
} MpStagingScreen;

extern void mp_screen_tick(MpStagingScreen *arg0);

/* Draws the staging screen: the common menu drawing, then the text entry widget at +0x740. */
void mp_staging_draw(MpStagingScreen *screen) {
    MpTextEntry *text_entry;

    mp_screen_tick(screen);
    text_entry = screen->text_entry;
    text_entry->vt->draw(text_entry);
}
