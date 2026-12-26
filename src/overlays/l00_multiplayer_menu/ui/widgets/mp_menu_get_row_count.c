#include "common.h"
#include "names/levels.h"

/* Returns the number of row elements. */
s32 mp_menu_get_row_count(void *menu) {
    return *(s32 *)((u8 *)menu + 92);
}
