#include "common.h"
#include "names/levels.h"

/* Returns the number of choices. */
s32 mp_choice_row_get_count(void *row) {
    return *(s32 *)((u8 *)row + 96);
}
