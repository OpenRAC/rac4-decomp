#include "common.h"
#include "names/game.h"

void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */
s32 func_L00_0062A8C8();                            /* extern */

/* Selects GUI page 4, queues the screen func_L00_0062A8C8 returns there, then reselects the
   previous page. */
void func_L00_0062C7C8(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(4);
    func_00501498(func_L00_0062A8C8());
    func_00505C90(func_L00_0062A8C8());
    gui_context_select(previous_context);
}
