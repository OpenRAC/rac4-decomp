/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_15DB80(s32, s32);
s32 mp_block_pool_initialize(s32, s32, s32, s32);

/* Constructs a block pool inside the given memory, through placement new, and returns it. */
s32 block_pool_create(s32 memory, s32 size, s32 block_size, s32 alignment) {
    return mp_block_pool_initialize(func_15DB80(0x20, memory), size, block_size, alignment);
}
