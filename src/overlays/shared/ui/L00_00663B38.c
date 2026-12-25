#include "common.h"
#include "names/game.h"

void func_00497980();                                 /* extern */
void func_004DC880();                                  /* extern */
void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */
s32 func_L00_00663AB0();                            /* extern */

/* Shows the screen func_L00_00663AB0 returns on GUI page 0, probably plays menu sound 5 and sets
   up the model viewer window. */
void func_L00_00663B38(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(0);
    func_00501498(func_L00_00663AB0());
    func_00505C90(func_L00_00663AB0());
    gui_context_select(previous_context);
    func_00497980(5);
    func_004DC880();
}
