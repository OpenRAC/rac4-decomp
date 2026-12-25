#include "common.h"
#include "names/game.h"

void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
s32 func_L00_00631800();                            /* extern */
void func_L00_00699150(s32);                           /* extern */

/* Calls func_L00_00699150 on the screen func_L00_00631800 returns, with GUI page 4 selected;
   this probably removes the screen. */
void func_L00_00635190(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(4);
    func_L00_00699150(func_L00_00631800());
    gui_context_select(previous_context);
}
