/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Rounds an address up to the next multiple of the alignment. */
u32 mp_block_pool_align(u32 address, u32 alignment) {
    u32 temp_hi;
    u32 var_a0;

    var_a0 = address;
    temp_hi = var_a0 % alignment;
    if (temp_hi != 0) {
        var_a0 += alignment - temp_hi;
    }
    return var_a0;
}
