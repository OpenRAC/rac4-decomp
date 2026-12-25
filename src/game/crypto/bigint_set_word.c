/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/bigint_set_word.c at 62550176. */

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern s32 bigint_grow_discard(s32, BigInt *);

/* Sets a big number to a single 64-bit word, allocating room if it has none. Returns 0 or the
   allocation error. */
s32 bigint_set_word(u64 value, BigInt *number) {
    s32 error;

    if (number->capacity <= 0) {
        error = bigint_grow_discard(2, number);
        if (error != 0) {
            return error;
        }
    }
    number->words[0] = value;
    number->count = 1;
    return 0;
}
