#include "ui_object.h"
#include "names/pal/game.h"

s32 gui_context_current_pal(void);
s32 gui_element_exists_pal(s32 arg0);
s32 gui_element_set_visible(s32 arg0, s32 arg1);

/* Selects the given context, clears the 20 entries 0x1D0001.. if the group exists, then restores the context. */
void func_00431278(s32 arg0)
{
    s32 index;
    s32 i;

    index = gui_context_current_pal();
    gui_context_select_pal(arg0);
    if (gui_element_exists_pal(0x1D0000) == 0) {
        gui_context_select_pal(index);
        return;
    }
    for (i = 0; i < 0x14; i++) {
        gui_element_set_visible(0x1D0001 + i, 0);
    }
    gui_context_select_pal(index);
}
