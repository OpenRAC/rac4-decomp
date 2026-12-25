/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity, count; u64 *words; } BigInt;
/* Sets the word count to end at the highest nonzero word at or below the given index, keeping at
   least one word. */
s32 bigint_trim(s32 top, BigInt *number) {
    while (number->words[top] == 0 && top > 0) {
        top--;
    }
    number->count = top + 1;
    return 0;
}
