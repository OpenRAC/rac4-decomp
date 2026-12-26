/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity, count; void *words; } BigInt;
s32 bigint_grow_discard(s32, BigInt *);
extern void mem_copy_checked(void *, void *, u32);
/* Copies the words of one big number into another, growing the destination if needed. Returns 0
   or the allocation error. */
s32 bigint_copy(BigInt *src, BigInt *dst) {
    s32 count = src->count;
    s32 error;
    if (dst->capacity < count) {
        error = bigint_grow_discard(count, dst);
        if (error != 0) {
            return error;
        }
    }
    mem_copy_checked(dst->words, src->words, count * 8);
    dst->count = count;
    return 0;
}
