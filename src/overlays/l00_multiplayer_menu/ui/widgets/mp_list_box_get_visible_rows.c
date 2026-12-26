#include "common.h"
#include "names/levels.h"

/* Returns the number of visible rows. */
s32 mp_list_box_get_visible_rows(u8 *list) {
    return *(s32 *)(list + 0x10E70);
}
