/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    s64 *words;
} BigInt;

/* Stores the number of leading zero bits of the top word, or 64 when that word is zero. */
s32 bigint_leading_zero_bits(BigInt *number, s32 *zeros_out)
{
    s64 word = number->words[number->count - 1];
    s32 zeros = 0;

    if (word != 0) {
        if (word >= 0) {
            do {
                word <<= 1;
                zeros++;
            } while ((word & 0x8000000000000000LL) == 0);
        }
        *zeros_out = zeros;
        return 0;
    }
    *zeros_out = 64;
    return 0;
}
