#include "common.h"
#include "names/game.h"

s32 func_00499DF8(s32);                             /* extern */
void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */

/* Shows the screen func_00499DF8 gives for a context on that context's GUI page, then reselects
   the previous page. */
void func_L00_00621BA8(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_00499DF8(context));
    func_00505C90(func_00499DF8(context));
    gui_context_select(previous_context);
}
