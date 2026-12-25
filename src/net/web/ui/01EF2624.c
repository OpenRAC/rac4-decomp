#include "common.h"

/* Returns the number of pairs in the list. */
s32 func_01EF2624(void *list) {
    return *(s32 *)((u8 *)list + 1024);
}
