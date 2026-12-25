#include "common.h"
#include "names/game.h"

void func_0049B208(s32);                               /* extern */
s32 gui_context_current();                                /* extern */

/* Goes back one menu page for the current GUI context. */
void func_L00_0064C310(void) {
    func_0049B208(gui_context_current());
}
