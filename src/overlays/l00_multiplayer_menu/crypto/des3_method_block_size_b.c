#include "common.h"
#include "names/levels.h"

/* Method that stores 8, the block size in bytes, in the second argument and returns 0. */
s32 des3_method_block_size_b(s32 unused, s32 *size_out) {
    *size_out = 8; return 0;
}
