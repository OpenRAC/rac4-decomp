#include "common.h"
#include "names/game.h"

typedef struct GuiSource GuiSource;
typedef struct {
    char pad[0x10];
    s32 (*update)(GuiSource *);
} GuiSourceVtable;
struct GuiSource {
    s32 f0;
    GuiSourceVtable *vtable;
};
typedef struct {
    char pad[0x2C];
    GuiSource *sources[12];
} GuiManagerState;
typedef struct {
    s32 f0;
    GuiManagerState *state;
} GuiManager;

/* Call the slot-0x10 method of each non-null entry (of 12) in the table at arg0->f4->f2C. */
void gui_manager_update_sources(GuiManager *arg0) {
    s32 i;
    GuiSource *p;

    for (i = 0; i < 12; i++) {
        p = arg0->state->sources[i];
        if (p != NULL) {
            p->vtable->update(p);
        }
    }
}
