/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/00431278.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

s32 gui_context_current(void);
s32 gui_context_select(s32 arg0);
s32 gui_element_exists(s32 arg0);
s32 gui_element_set_visible(s32 arg0, s32 arg1);

/* Selects the given context, clears the 20 entries 0x1D0001.. if the group exists, then restores the context. */
void func_00430DF0(s32 arg0)
{
    s32 index;
    s32 i;

    index = gui_context_current();
    gui_context_select(arg0);
    if (gui_element_exists(0x1D0000) == 0) {
        gui_context_select(index);
        return;
    }
    for (i = 0; i < 0x14; i++) {
        gui_element_set_visible(0x1D0001 + i, 0);
    }
    gui_context_select(index);
}
