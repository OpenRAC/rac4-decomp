#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s32 bit_index_of_mask(s32);
extern s32 spark_pool_used_bits_short[];
extern u8 spark_pool_short[];

// Finds the first word of `spark_pool_used_bits_short` with a free bit, marks that bit used, and returns the 0x50-byte slot of `spark_pool_short` it names (NULL when all eight words are full).
void *spark_pool_alloc(void) {
    void *slot = NULL;
    s32 *used_bits = spark_pool_used_bits_short;
    s32 word_index = 0;
    s32 temp_a0;
    s32 temp_v0;

    do {
        temp_a0 = ~*used_bits;
        if (temp_a0 == 0) {
            word_index += 1;
            used_bits += 1;
        } else {
            temp_v0 = bit_index_of_mask(temp_a0);
            *used_bits |= 1 << temp_v0;
            slot = spark_pool_short + ((temp_v0 + (word_index << 5)) * 0x50);
            break;
        }
    } while (word_index < 8);
    return slot;
}
