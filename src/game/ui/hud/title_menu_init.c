#include "common.h"
#include "names/game.h"

extern s8 D_0021F660;

/* Sets the flag that makes `title_menu_open` run `savegame_load_default` on its next call. */
void title_menu_init(void) {
    D_0021F660 = 1;
}
