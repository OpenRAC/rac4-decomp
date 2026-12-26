/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00514CF8. */
#include "common.h"
#include "names/pal/game.h"

extern void mem_set_checked(void *, s32, s32);
extern void mem_copy_checked(void *, void *, s32);
extern void bigint_init(s32 *);
extern s32 bigint_copy(void *, void *);
typedef struct { s32 capacity; s32 count; unsigned long *words; } BigInt;
extern s32 bigint_grow_discard(s32, void *);
extern void bigint_free(void *);
extern s32 mem_move_checked(void *, void *, s32);

/* Shifts a big number up by whole words, filling with zeros, and trims leading zero words.
   Returns 0 or the allocation error. */
s32 bigint_shift_words_left(s32 shift, BigInt *number) {
    BigInt tmp;
    s32 old_count;
    s32 count;
    s32 error;
    s32 bytes;
    s32 b2;
    unsigned long *p;
    unsigned long *q;

    if (shift <= 0) {
        return 0;
    }
    old_count = number->count;
    count = old_count + shift;
    if (number->capacity < count) {
        bytes = shift * 8;
        while (bigint_init((s32 *)&tmp), (error = bigint_copy(number, &tmp)) == 0 && (error = bigint_grow_discard(count + 1, number)) == 0) {
            mem_set_checked(number->words, 0, bytes);
            mem_copy_checked((u8 *)number->words + bytes, tmp.words, old_count * 8);
            p = &number->words[count - 1];
            if (*p == 0 && count > 1) {
                q = p;
                do {
                    q--;
                    count--;
                } while (*q == 0 && count > 1);
            }
            number->count = count;
            break;
        }
        bigint_free(&tmp);
        return error;
    }
    b2 = shift * 8;
    mem_move_checked((u8 *)number->words + b2, number->words, old_count * 8);
    mem_set_checked(number->words, 0, b2);
    p = &number->words[count - 1];
    if (*p == 0 && count > 1) {
        q = p;
        do {
            q--;
            count--;
        } while (*q == 0 && count > 1);
    }
    number->count = count;
    return 0;
}
