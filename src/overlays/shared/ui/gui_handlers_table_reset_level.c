#include "common.h"
#include "names/levels.h"

/* Writes 0 to the word and returns its address. */
s32 *gui_handlers_table_reset_level(s32 *out) {
    *out = 0;
    return out;
}
