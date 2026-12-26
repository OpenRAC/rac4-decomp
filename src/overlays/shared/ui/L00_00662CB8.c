#include "common.h"
#include "names/game.h"

void ui_menu_back();                                 /* extern */

/* Goes back one menu page for context 0. */
void func_L00_00662CB8(void) {
    ui_menu_back(0);
}
