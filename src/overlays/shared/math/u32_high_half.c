#include "common.h"
#include "names/levels.h"

/* Returns the high 16 bits of a word. */
u32 u32_high_half(u32 arg0) {
    return arg0 >> 0x10;
}
