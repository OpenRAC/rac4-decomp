/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; void *words; } BigInt;
extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
extern void mem_copy_checked(void *, void *, s32);
extern void lib_free(void *);
/* Raises the capacity of a big number to the requested words, keeping its value; on allocation
   failure the number is emptied and 0x100 is returned. */
s32 bigint_grow_keep(s32 capacity_needed, BigInt *number) {
    s32 result = 0;
    void *words;
    void *new_words;
    s32 bytes = capacity_needed * 8;
    if (number->capacity < capacity_needed) {
        if (number->words == 0) {
            number->capacity = capacity_needed;
            words = lib_malloc(bytes);
            number->words = words;
            if (words == 0) {
                number->capacity = 0;
                return 0x100;
            }
            return 0;
        }
        new_words = lib_malloc(bytes);
        if (new_words != 0) {
            mem_copy_checked(new_words, number->words, number->count * 8);
            mem_set_checked(number->words, 0, number->capacity * 8);
            lib_free(number->words);
            number->capacity = capacity_needed;
            number->words = new_words;
            return 0;
        }
        mem_set_checked(number->words, 0, number->capacity * 8);
        lib_free(number->words);
        number->capacity = 0;
        number->count = 0;
        number->words = 0;
        return 0x100;
    }
    return result;
}
