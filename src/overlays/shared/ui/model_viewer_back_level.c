#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_menu_back();                                 /* extern */

/* Goes back one menu page for context 0. */
void model_viewer_back_level(void) {
    ui_menu_back(0);
}
