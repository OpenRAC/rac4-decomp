#include "common.h"
#include "names/levels.h"

/* Returns the active byte. */
u8 mp_list_box_is_active(u8 *list) {
    return *(u8 *)(list + 0x10E78);
}
