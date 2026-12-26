#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
s32 hud_popup_shared_screen_get_level();                            /* extern */
void gui_id_base_clear_level(s32);                           /* extern */

/* Calls `gui_id_base_clear_level` on the screen `hud_popup_shared_screen_get_level` returns, with GUI page 4 selected;
   this probably removes the screen. */
void hud_popup_shared_screen_close_level(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(4);
    gui_id_base_clear_level(hud_popup_shared_screen_get_level());
    gui_context_select(previous_context);
}
