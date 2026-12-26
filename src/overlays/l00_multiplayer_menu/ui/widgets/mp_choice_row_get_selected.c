#include "common.h"
#include "names/levels.h"

/* Returns the selected choice index, or -1. */
s32 mp_choice_row_get_selected(void *row) {
    return *(s32 *)((u8 *)row + 5288);
}
