#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void hud_moby_delete_all();                                  /* extern */

/* Deletes the HUD's mobys through `hud_moby_delete_all`. */
void hud_moby_delete_all_level(void) {
    hud_moby_delete_all();
}
