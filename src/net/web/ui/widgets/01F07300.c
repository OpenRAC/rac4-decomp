/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01F07320();

/* Returns whether func_01F07320 returns non-zero. */
s32 func_01F07300(void) {
    return func_01F07320() != 0;
}
