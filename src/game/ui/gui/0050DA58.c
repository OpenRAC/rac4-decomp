#include "common.h"

/* Sets bit 16 of an element's option word (group layout skips children with it) and returns 0. */
s32 func_0050DA58(s32 *element) {
    element[3] = element[3] | 0x10000;
    return 0;
}
