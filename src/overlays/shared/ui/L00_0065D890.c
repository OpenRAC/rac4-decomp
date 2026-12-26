#include "common.h"
#include "names/game.h"

void ui_menu_back();                                 /* extern */

/* Goes back one menu page for context 0. */
void func_L00_0065D890(void) {
    ui_menu_back(0);
}
