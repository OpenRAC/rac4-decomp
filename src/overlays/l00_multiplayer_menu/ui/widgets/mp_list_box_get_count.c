#include "common.h"
#include "names/levels.h"

/* Returns the number of entries. */
s32 mp_list_box_get_count(void *list) {
    return *(s32 *)((u8 *)list + 2140);
}
