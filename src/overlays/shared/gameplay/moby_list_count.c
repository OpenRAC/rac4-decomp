#include "common.h"
#include "names/levels.h"

/* Returns the number of entries in a moby list. */
s32 moby_list_count(void *list) {
    return *(s32 *)((u8 *)list + 64);
}
