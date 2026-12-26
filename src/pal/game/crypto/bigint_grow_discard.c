/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* Raises the capacity of a big number to count words without keeping its value. Returns 0 or
   0x100 when out of memory. */
s32 bigint_grow_discard(s32 capacity_needed, BigInt *number)
{
    u64 *new_words;
    s32 error;
    s32 bytes = capacity_needed * 8;

    if (number->capacity >= capacity_needed) {
        return 0;
    }
    if (number->words == NULL) {
        number->capacity = capacity_needed;
        number->words = lib_malloc(bytes);
        if (number->words != NULL) {
            return 0;
        }
        number->capacity = 0;
        return 0x100;
    }
    new_words = lib_malloc(bytes);
    if (new_words != NULL) {
        mem_set_checked(number->words, 0, number->capacity * 8);
        lib_free(number->words);
        number->capacity = capacity_needed;
        number->words = new_words;
        error = 0;
    } else {
        mem_set_checked(number->words, 0, number->capacity * 8);
        lib_free(number->words);
        number->capacity = 0;
        number->words = NULL;
        error = 0x100;
    }
    number->count = 0;
    return error;
}
