/* cflags: -mno-split-addresses */
#include "common.h"

extern void *func_0054A980(s32);

/* Returns the first word of a challenge set record, which is its level number. */
s32 func_0054AB78(s32 set_index) {
    return *(s32 *)func_0054A980(set_index);
}
