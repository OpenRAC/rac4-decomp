#include "common.h"
#include "names/levels.h"

extern s32 func_L15_004D7108(s32);
extern s32 D_39FE50[];
extern u8 D_39AE50[];

// Finds the first word of D_39FE50 with a free bit, marks that bit used, and returns the 0x50-byte slot of D_39AE50 it names (NULL when all eight words are full).
void *spark_pool_alloc(void) {
    void *slot = NULL;
    s32 *used_bits = D_39FE50;
    s32 word_index = 0;
    s32 temp_a0;
    s32 temp_v0;

    do {
        temp_a0 = ~*used_bits;
        if (temp_a0 == 0) {
            word_index += 1;
            used_bits += 1;
        } else {
            temp_v0 = func_L15_004D7108(temp_a0);
            *used_bits |= 1 << temp_v0;
            slot = D_39AE50 + ((temp_v0 + (word_index << 5)) * 0x50);
            break;
        }
    } while (word_index < 8);
    return slot;
}
