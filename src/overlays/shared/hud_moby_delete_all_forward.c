#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void hud_moby_delete_all();                                  /* extern */

/* Calls `hud_moby_delete_all`. */
void hud_moby_delete_all_forward(void) {
    hud_moby_delete_all();
}
