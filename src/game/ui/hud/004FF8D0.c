#include "common.h"

/* Stores the page's loaded layout data pointer (+0x2674). */
void func_004FF8D0(u8 **page, s32 resource) {
    *(s32 *)(*page + 0x2674) = resource;
}
