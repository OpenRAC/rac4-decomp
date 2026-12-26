/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ******gui_id_base_next();

/* Gives *id_base a new element id base when it has none. */
void gui_id_base_ensure(s32 *******id_base) {
    if (*id_base == NULL) {
        *id_base = gui_id_base_next();
    }
}
