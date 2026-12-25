#include "common.h"
#include "names/game.h"

void gui_context_current();                                  /* extern */

/* Calls `gui_context_current`, which returns the index of the selected GUI context. */
void func_L00_00654088(void) {
    gui_context_current();
}
