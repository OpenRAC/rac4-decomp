#include "common.h"
#include "names/levels.h"

/* Returns the selected item index. */
s32 mp_menu_get_selected_index(void *menu) {
    return *(s32 *)((u8 *)menu + 1316);
}
