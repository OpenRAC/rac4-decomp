#include "common.h"
#include "names/levels.h"

/* Returns the address plus the size rounded up to the alignment, a power of two. */
s32 align_up_end(s32 size, s32 alignment, s32 address) {
    return ((address + size + alignment) - 1) & -alignment;
}
