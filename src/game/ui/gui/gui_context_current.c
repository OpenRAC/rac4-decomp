#include "common.h"
#include "names/game.h"

extern void *func_005010E0();
extern s32 D_00222038_[];

/* Returns the index of the currently selected GUI context (the word at +0x14 of the manager's
   data), or -1 when the manager has none. */
s32 gui_context_current(void) {
    void *manager;
    void *data;
    s32 index;

    manager = D_00222038_;
    if (*(void **)((u8 *)D_00222038_ + 4) == NULL) {
        manager = func_005010E0();
    }
    data = *(void **)((u8 *)manager + 4);
    index = -1;
    if (data != NULL) {
        index = *(s32 *)((u8 *)data + 0x14);
    }
    return index;
}
