#include "common.h"
#include "names/game.h"

// Store zero in the word the first argument points to.
void gui_id_base_clear(s32 *a0) {
    gui_id_base_set(a0, 0);
}
