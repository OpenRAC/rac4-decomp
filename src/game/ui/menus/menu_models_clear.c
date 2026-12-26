/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_moby_delete_all();

/* Clears the menu models and view through `hud_moby_delete_all`. */
void menu_models_clear(void) {
    hud_moby_delete_all();
}
