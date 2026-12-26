#include "common.h"
#include "names/levels.h"

/* Stores the number of row elements. */
void mp_menu_set_row_count(void *menu, s32 count) {
    *(s32 *)((u8 *)menu + 92) = count;
}
