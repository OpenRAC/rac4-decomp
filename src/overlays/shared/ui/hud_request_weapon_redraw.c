#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void quick_select_request_split_redraw();                                  /* extern */
void func_004AF168();                                  /* extern */

/* Calls `quick_select_request_split_redraw` and then func_004AF168. */
void hud_request_weapon_redraw(void) {
    quick_select_request_split_redraw();
    func_004AF168();
}
