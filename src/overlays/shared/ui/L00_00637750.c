#include "common.h"
#include "names/game.h"

extern s32 D_00222770;

void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */
s32 func_L00_006375C0(s32);                         /* extern */
extern s32 D_00222770;

/* Marks a context in the mask D_00222770 and shows the screen func_L00_006375C0 returns on that
   context's GUI page, then reselects the previous page. */
void func_L00_00637750(s32 context) {
    s32 previous_context;

    D_00222770 = D_00222770 | (1 << context);
    previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_L00_006375C0(context));
    func_00505C90(func_L00_006375C0(context));
    gui_context_select(previous_context);
}
