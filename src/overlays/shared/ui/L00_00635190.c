#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
s32 map_shared_screen_get_level();                            /* extern */
void func_L00_00699150(s32);                           /* extern */

/* Calls func_L00_00699150 on the screen `map_shared_screen_get_level` returns, with GUI page 4 selected;
   this probably removes the screen. */
void func_L00_00635190(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(4);
    func_L00_00699150(map_shared_screen_get_level());
    gui_context_select(previous_context);
}
