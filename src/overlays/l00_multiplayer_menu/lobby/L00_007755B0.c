#include "common.h"

/* Returns the byte size of an entry pool: 0x10 of header plus 0x24 per entry. */
s32 func_L00_007755B0(s32 a0, s32 capacity) {
    return capacity * 0x24 + 0x10;
}
