#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_manager_init();
extern s32 gui_manager_view[];

/* Returns the index of the currently selected GUI context (the word at +0x14 of the manager's
   data), or -1 when the manager has none. */
s32 gui_context_current(void) {
    void *manager;
    void *data;
    s32 index;

    manager = gui_manager_view;
    if (*(void **)((u8 *)gui_manager_view + 4) == NULL) {
        manager = gui_manager_init();
    }
    data = *(void **)((u8 *)manager + 4);
    index = -1;
    if (data != NULL) {
        index = *(s32 *)((u8 *)data + 0x14);
    }
    return index;
}
