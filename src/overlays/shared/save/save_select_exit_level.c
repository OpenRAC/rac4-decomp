#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void save_select_exit();                                  /* extern */

/* Leaves the save screen through `save_select_exit`. */
void save_select_exit_level(void) {
    save_select_exit();
}
