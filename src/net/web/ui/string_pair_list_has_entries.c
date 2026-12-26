#include "common.h"
#include "names/net.h"

/* Returns whether the pair list is non-empty. */
s32 string_pair_list_has_entries(u8 *list) {
    return *(s32 *)(list + 0x400) > 0;
}
