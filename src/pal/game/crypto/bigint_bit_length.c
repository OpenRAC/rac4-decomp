/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

/* Returns the number of bits up to the highest set bit of the top word, counting all lower
   words; 0 without words. */
s32 bigint_bit_length(BigInt *number)
{
    s32 top_index;
    s32 bits;
    u64 word;

    if (number->words != NULL) {
        top_index = number->count - 1;
        bits = 1;
        for (word = number->words[top_index] >> 1; word != 0; word >>= 1) {
            bits++;
        }
        return top_index * 64 + bits;
    }
    return 0;
}
