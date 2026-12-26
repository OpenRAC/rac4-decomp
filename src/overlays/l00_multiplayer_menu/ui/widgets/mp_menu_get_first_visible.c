#include "common.h"
#include "names/levels.h"

/* Returns the index of the first visible item. */
s32 mp_menu_get_first_visible(void *menu) {
    return *(s32 *)((u8 *)menu + 1324);
}
