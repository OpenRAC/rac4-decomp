#include "common.h"
#include "names/game.h"

/* Returns 1 when the word at the address is non-zero. */
s32 gui_table_ref_is_set(s32 *word) {
    return *word != 0;
}
