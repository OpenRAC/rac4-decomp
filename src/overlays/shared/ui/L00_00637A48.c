#include "common.h"
#include "names/game.h"

extern s32 D_00222798;

void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
s32 func_L00_006378B8(s32);                         /* extern */
extern s32 D_00222798;

/* Marks a context in the mask D_00222798 and shows the screen func_L00_006378B8 returns on that
   context's GUI page, then reselects the previous page. */
void func_L00_00637A48(s32 context) {
    s32 previous_context;

    D_00222798 = D_00222798 | (1 << context);
    previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(func_L00_006378B8(context));
    gui_queue_screen(func_L00_006378B8(context));
    gui_context_select(previous_context);
}
