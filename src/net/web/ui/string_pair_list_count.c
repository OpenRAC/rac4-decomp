#include "common.h"
#include "names/net.h"

/* Returns the number of pairs in the list. */
s32 string_pair_list_count(void *list) {
    return *(s32 *)((u8 *)list + 1024);
}
