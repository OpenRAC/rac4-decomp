#include "common.h"

s32 func_00496480();

/* Returns the address 0x18C00 bytes into the block that func_00496480 allocates on first use. */
s32 func_004964C8(void) {
    return func_00496480() + 0x18C00;
}
