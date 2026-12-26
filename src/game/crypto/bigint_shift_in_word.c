/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; s64 *words; } BigInt;
extern s32 bigint_grow_keep(s32, BigInt *);
extern s32 mem_move_checked(void *, void *, s32);
/* Shifts a big number up by one 64-bit word and puts x in the lowest word. Returns 0 or the
   allocation error. */
s32 bigint_shift_in_word(s64 word, BigInt *number) {
    s32 n = number->count;
    s64 *d = number->words;
    s32 bytes = n * 8;
    s32 error;
    if (d[n - 1] != 0) {
        if (number->capacity < n + 1) {
            error = bigint_grow_keep(n + 2, number);
            if (error != 0) {
                return error;
            }
        }
        mem_move_checked(number->words + 1, number->words, bytes);
        number->words[0] = word;
        number->count++;
        return 0;
    }
    d[0] = word;
    number->count = 1;
    return 0;
}
