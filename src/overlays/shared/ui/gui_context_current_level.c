#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_context_current();                                  /* extern */

/* Calls `gui_context_current`, which returns the index of the selected GUI context. */
void gui_context_current_level(void) {
    gui_context_current();
}
