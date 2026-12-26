#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiManager {
    s32 f0;
    char *state;
} GuiManager;
extern GuiManager gui_manager[];
extern GuiManager *gui_manager_init(void);
extern s32 gui_page_set_root(void *, s32, s32);

/* Add a resource handle to the active object's indexed slot. */
s32 gui_set_page_root(s32 index, s32 handle)
{
    GuiManager *p;
    char *state;
    void *selected;
    s32 result = 0;
    if (gui_manager[0].state)
        p = gui_manager;
    else
        p = gui_manager_init();
    state = p->state;
    selected = 0;
    if (state)
        selected = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    if (selected)
        result = gui_page_set_root(selected, index, handle);
    return result;
}
