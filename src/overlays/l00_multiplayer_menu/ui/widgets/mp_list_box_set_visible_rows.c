#include "common.h"
#include "names/levels.h"

/* Stores the number of visible rows. */
void mp_list_box_set_visible_rows(u8 *list, s32 rows) {
    *(s32 *)(list + 0x10E70) = rows;
}
