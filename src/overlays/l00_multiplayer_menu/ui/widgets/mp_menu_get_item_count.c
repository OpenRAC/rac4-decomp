#include "common.h"
#include "names/levels.h"

/* Returns the number of child widgets. */
s32 mp_menu_get_item_count(void *menu) {
    return *(s32 *)((u8 *)menu + 288);
}
