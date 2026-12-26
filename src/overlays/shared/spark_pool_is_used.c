#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s32 spark_pool_used_bits_short[];

// Test bit arg0 in the word table.
s32 spark_pool_is_used(s32 arg0) {
    return spark_pool_used_bits_short[arg0 >> 5] & (1 << (arg0 & 0x1F));
}
