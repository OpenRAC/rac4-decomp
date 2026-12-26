#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_element_type = 1;

/* Returns `gui_element_type`. */
s32 gui_element_get_type(void) {
    return gui_element_type;
}
