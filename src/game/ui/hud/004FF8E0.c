#include "common.h"

/* Returns the page's loaded layout data pointer (+0x2674). */
s32 func_004FF8E0(u8 **page) {
    return *(s32 *)(*page + 0x2674);
}
