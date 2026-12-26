#include "common.h"
#include "names/game.h"

void ui_menu_back(s32);                               /* extern */
s32 gui_context_current();                                /* extern */

/* Goes back one menu page for the current GUI context. */
void func_L00_0065F7D0(void) {
    ui_menu_back(gui_context_current());
}
