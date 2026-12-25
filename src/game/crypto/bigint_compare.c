/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
/* Compares two big numbers by word count and then from the top word down; returns 1, -1 or 0. */
s32 bigint_compare(BigInt *x, BigInt *y) {
    s32 count = x->count;
    s32 i;
    u64 *x_words = x->words;
    s32 result = (y->count < count) ? 1 : -1;
    u64 *y_words = y->words;
    if (count != y->count) return result;
    for (i = count - 1; i >= 0 && x_words[i] == y_words[i]; i--);
    if (i < 0) return 0;
    return (x_words[i] > y_words[i]) ? 1 : -1;
}
