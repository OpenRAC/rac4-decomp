#include "common.h"
#include "names/game.h"

void func_00497980();                                 /* extern */
void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */
s32 func_L00_00657D68(s32);                         /* extern */

/* Shows the screen func_L00_00657D68 returns on a context's GUI page, then reselects the
   previous page. Then probably plays menu sound 0xB. */
void func_L00_00657FC8(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_L00_00657D68(context));
    func_00505C90(func_L00_00657D68(context));
    gui_context_select(previous_context);
    func_00497980(0xB);
}
