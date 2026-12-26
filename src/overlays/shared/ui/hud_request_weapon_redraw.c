#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void quick_select_request_split_redraw();                                  /* extern */
void dpad_hud_request_redraw();                                  /* extern */

/* Calls `quick_select_request_split_redraw` and then `dpad_hud_request_redraw`. */
void hud_request_weapon_redraw(void) {
    quick_select_request_split_redraw();
    dpad_hud_request_redraw();
}
