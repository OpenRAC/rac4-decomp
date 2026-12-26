#include "common.h"
#include "names/game.h"

/* Clears the word at the address and returns the address. */
s32 *gui_table_ref_construct(s32 *word) {
    *word = 0;
    return word;
}
