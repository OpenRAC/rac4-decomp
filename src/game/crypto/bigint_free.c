/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity, count; void *words; } BigInt;
extern void *mem_set_checked(void *, s32, u32);
extern s32 lib_free(void *);
/* Wipes and frees the words of a big number and zeroes its capacity and count. */
void bigint_free(BigInt *number) {
    if (number->words != 0) {
        mem_set_checked(number->words, 0, number->capacity * 8);
        lib_free(number->words);
        number->words = 0;
    }
    number->capacity = 0;
    number->count = 0;
}
