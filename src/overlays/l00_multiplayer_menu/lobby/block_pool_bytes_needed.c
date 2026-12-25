/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 mp_block_pool_align(s32, s32);

/* Returns the bytes a pool of the given number of blocks takes from the memory address,
   including the header and alignment. */
s32 block_pool_bytes_needed(s32 memory, s32 count, s32 block_size, s32 alignment) {
    s32 stride;

    stride = mp_block_pool_align(mp_block_pool_align(block_size, 4) + 4, alignment);
    return (mp_block_pool_align(memory + 0x20, alignment) + (stride * count)) - memory;
}
